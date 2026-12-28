"""PE/COFF parsing and the byte comparison that decides whether a function matches."""
import re
import struct
from dataclasses import dataclass

IMAGE_BASE = 0x140000000

ADDR64, ADDR32, ADDR32NB, REL32, REL32_5, SECTION, SECREL = 1, 2, 3, 4, 9, 10, 11
RELOC_SIZE = {ADDR64: 8, SECTION: 2}  # every other supported type is 4 bytes wide

# A plain identifier ending in an address (`sub_140001000`, `g_1416f5cf0`), also when it is
# the first component of a C++ mangled name. Class members (`??1sub_...@@`) are left out on
# purpose: there the address names the class, not the symbol.
VA_NAME = re.compile(r"^\??[A-Za-z_]\w*_(1[0-9a-fA-F]{8})(?:@|$)")


class Image:
    """The original executable, addressed by virtual address."""

    def __init__(self, data):
        self.data = data
        pe = struct.unpack_from("<I", data, 0x3C)[0]
        if data[:2] != b"MZ" or data[pe:pe + 4] != b"PE\0\0":
            raise ValueError("not a PE file")
        count, opt_size = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
        self.size = struct.unpack_from("<I", data, pe + 24 + 56)[0]
        table = pe + 24 + opt_size
        # (virtual size, rva, raw size, raw pointer)
        self.sections = [struct.unpack_from("<IIII", data, table + 40 * i + 8) for i in range(count)]

    def offset(self, va, size=1):
        """File offset of [va, va+size), or None if it is not entirely backed by the file."""
        rva = va - IMAGE_BASE
        for _, start, raw_size, raw in self.sections:
            if start <= rva and rva + size <= start + raw_size:
                return raw + rva - start
        return None

    def read(self, va, size):
        off = self.offset(va, size)
        return None if off is None else self.data[off:off + size]

    def contains(self, va):
        return IMAGE_BASE <= va < IMAGE_BASE + self.size


@dataclass
class Section:
    name: str
    data: bytes
    relocs: list  # (offset, symbol index, type)
    is_code: bool
    has_data: bool


@dataclass
class Symbol:
    name: str
    value: int
    section: int  # 1-based; <= 0 means external/absolute
    is_function: bool


class Object:
    """A COFF .obj file."""

    def __init__(self, data):
        machine, nsec, _, symtab, nsym, opt, _ = struct.unpack_from("<HHIIIHH", data, 0)
        if machine != 0x8664:
            raise ValueError("not an x64 COFF object")
        strtab = symtab + 18 * nsym

        def name_of(raw):
            if raw[:4] == b"\0\0\0\0":
                start = strtab + struct.unpack_from("<I", raw, 4)[0]
                return data[start:data.index(b"\0", start)].decode("latin1")
            return raw.rstrip(b"\0").decode("latin1")

        self.sections = []
        for i in range(nsec):
            head = 20 + opt + 40 * i
            raw_size, raw, rel, _, nrel, _, flags = struct.unpack_from("<IIIIHHI", data, head + 16)
            if flags & 0x01000000 and nrel == 0xFFFF:  # IMAGE_SCN_LNK_NRELOC_OVFL
                raise ValueError("object with more than 65535 relocations is not supported")
            self.sections.append(Section(
                data[head:head + 8].rstrip(b"\0").decode("latin1"),
                data[raw:raw + raw_size] if raw else b"",
                [struct.unpack_from("<IIH", data, rel + 10 * k) for k in range(nrel)],
                bool(flags & 0x20), bool(raw)))
        self.symbols = {}
        i = 0
        while i < nsym:
            pos = symtab + 18 * i
            value, section, kind, _, aux = struct.unpack_from("<IhHBB", data, pos + 8)
            self.symbols[i] = Symbol(name_of(data[pos:pos + 8]), value, section, kind == 0x20)
            i += 1 + aux


@dataclass
class Result:
    """Outcome of a comparison.

    proof: "exact"    every byte is equal once relocations are applied
           "scaffold" the same, but only thanks to invented code: a made-up parent for an
                      exception funclet, or a wrong body for another function of the game
           "struct"   code bytes are equal, but some reference is proven wrong
           "nomatch"  code bytes differ
    refs:  "none"     the function has no relocations
           "proven"   every target is known from its name or from its contents
           "derived"  at least one target was read back from the original (weaker)
    """
    proof: str
    refs: str = ""
    detail: str = ""
    linked: bytes = b""


_RANK = {"nomatch": 0, "struct": 1, "scaffold": 2, "exact": 3}
FUNCLET = re.compile(r"(?:dtor|catch|filt|fin)\$\d")
_REFS = {"": 0, "derived": 1, "proven": 2, "none": 3}


def _literal_matches(obj, sym, target, image):
    """Compare a constant emitted by the compiler with the original. None = cannot tell."""
    if sym.section <= 0:
        return None
    sec = obj.sections[sym.section - 1]
    if sec.is_code or not sec.has_data or sec.relocs or not sym.name.startswith(("__real@", "__xmm@", "__ymm@", "??_C@")):
        return None
    body = sec.data[sym.value:]
    return image.read(target, len(body)) == body


def _compare_at(obj, sym, va, size, original, image):
    sec = obj.sections[sym.section - 1]
    ours = bytearray(sec.data[sym.value:sym.value + size])
    if len(ours) < size:
        return Result("nomatch", detail=f"our function is shorter ({len(ours)} < {size} bytes)")
    seen, errors, derived, count = {}, [], False, 0
    for offset, index, kind in sec.relocs:
        site = offset - sym.value
        width = RELOC_SIZE.get(kind, 4)
        if site + width <= 0 or site >= size:
            continue
        if site < 0 or site + width > size:
            return Result("nomatch", detail=f"relocation crosses the end of the function at +{site:#x}")
        count += 1
        ref = obj.symbols[index]
        if REL32 <= kind <= REL32_5:
            # kind is also the distance from the field to the next instruction
            addend, base, fmt = struct.unpack_from("<i", ours, site)[0], va + site + kind, "<i"
        elif kind == ADDR64:
            addend, base, fmt = struct.unpack_from("<Q", ours, site)[0], 0, "<Q"
        elif kind == ADDR32NB:
            addend, base, fmt = struct.unpack_from("<I", ours, site)[0], IMAGE_BASE, "<I"
        else:
            return Result("nomatch", detail=f"unsupported relocation type {kind} at +{site:#x}")
        # Target the original uses at this place.
        target = struct.unpack_from(fmt, original, site)[0] + base - addend
        known = VA_NAME.match(ref.name)
        if known:
            if int(known.group(1), 16) != target:
                errors.append(f"{ref.name} should be {target:#x}")
        elif not image.contains(target):
            errors.append(f"{ref.name} resolves outside the image")
        else:
            literal = _literal_matches(obj, ref, target, image)
            if literal is False:
                errors.append(f"constant {ref.name} differs from the original at {target:#x}")
            elif literal is None:
                derived = True
        if seen.setdefault(ref.name, target) != target:
            errors.append(f"{ref.name} stands for both {seen[ref.name]:#x} and {target:#x}")
        # Link with the symbol's own address when it has one, never with the original's.
        final = int(known.group(1), 16) if known else target
        try:
            struct.pack_into(fmt, ours, site, final + addend - base)
        except struct.error:
            errors.append(f"{ref.name} is out of range")
    if errors:
        # Is the code equal apart from the relocated fields?
        masked = set()
        for offset, _, kind in sec.relocs:
            masked.update(range(offset - sym.value, offset - sym.value + RELOC_SIZE.get(kind, 4)))
        if all(ours[i] == original[i] for i in range(size) if i not in masked):
            return Result("struct", detail="; ".join(dict.fromkeys(errors)))
    for i in range(size):
        if ours[i] != original[i]:
            return Result("nomatch", detail=f"first difference at +{i:#x}: ours {ours[i:i+8].hex()} original {original[i:i+8].hex()}")
    return Result("exact", "none" if not count else "derived" if derived else "proven", linked=bytes(ours))


def _invented(obj, functions, sym, va, image):
    """Why an exact match at `va` rests on invented code, or "" if it does not."""
    real = {}  # functions of the object named after another address of the game: do they match?
    for other in functions:
        known = VA_NAME.match(other.name)
        if known and int(known.group(1), 16) != va and not FUNCLET.search(other.name):
            address, sec = int(known.group(1), 16), obj.sections[other.section - 1]
            ends = [s.value for s in functions if s.section == other.section and s.value > other.value]
            size = min(ends, default=len(sec.data)) - other.value
            body = image.read(address, size)
            real[known.group(1)] = bool(body) and _compare_at(obj, other, address, size, body, image).proof == "exact"
    wrong = [f"sub_{k}" for k, ok in real.items() if not ok]
    if wrong:
        return f"wrong body for {', '.join(wrong)}"
    if FUNCLET.search(sym.name) and not any(k in sym.name for k in real):
        return "funclet of an invented parent"
    return ""


def compare(obj_data, va, size, image):
    """Compare the function at `va` with the best candidate in an .obj.

    Every function in the object is tried, because exception funclets and compiler-generated
    destructors are matched through the parent function that makes the compiler emit them.
    """
    original = image.read(va, size)
    if original is None:
        return Result("nomatch", detail="address range is not in the executable")
    obj = Object(obj_data)
    best = Result("nomatch", detail="no function in the object")
    named = f"sub_{va:x}"
    symbols = [s for s in obj.symbols.values()
               if s.section > 0 and s.is_function and obj.sections[s.section - 1].is_code]
    symbols.sort(key=lambda s: named not in s.name)  # the requested name gives the best diagnostics
    for sym in symbols:
        result = _compare_at(obj, sym, va, size, original, image)
        if result.proof == "exact" and (reason := _invented(obj, symbols, sym, va, image)):
            result = Result("scaffold", detail=reason)
        if (_RANK[result.proof], _REFS[result.refs]) > (_RANK[best.proof], _REFS[best.refs]) or best.detail == "no function in the object":
            best = result
    return best
