"""Tests for the matching tools. They need neither the game nor MSVC."""
import struct
import sys
import unittest
from pathlib import Path
from xml.etree import ElementTree

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
from binfmt import ADDR64, IMAGE_BASE, REL32, Image, compare  # noqa: E402
import chart  # noqa: E402
from build_exe import rebuild  # noqa: E402
from compiler import valid_flags  # noqa: E402

VA = IMAGE_BASE + 0x1000
DATA_VA = IMAGE_BASE + 0x1100


def make_image(code, data=b""):
    """Minimal PE with one section at RVA 0x1000; `data` goes to DATA_VA."""
    body = code.ljust(0x100, b"\xcc") + data.ljust(0x100, b"\0")
    pe = bytearray(0x400)
    pe[:2] = b"MZ"
    struct.pack_into("<I", pe, 0x3C, 0x80)
    pe[0x80:0x84] = b"PE\0\0"
    struct.pack_into("<H", pe, 0x86, 1)
    struct.pack_into("<H", pe, 0x94, 0xF0)
    struct.pack_into("<I", pe, 0x98 + 56, 0x3000)
    struct.pack_into("<8sIIII", pe, 0x98 + 0xF0, b".text", len(body), 0x1000, len(body), 0x400)
    return Image(bytes(pe) + body)


def make_obj(code, relocs=(), symbols=(), literal=b"", literal_flags=0x40000040):
    """COFF object: section 1 is code, section 2 is a literal. Symbol 0 is the function."""
    sections = [(b".text$mn", code, list(relocs), 0x60000020), (b".rdata", literal, [], literal_flags)]
    pos, heads, blobs = 20 + 40 * len(sections), b"", b""
    for name, body, rel, flags in sections:
        raw = pos + len(blobs)
        blobs += body + b"".join(struct.pack("<IIH", *r) for r in rel)
        heads += struct.pack("<8sIIIIIIHHI", name, 0, 0, len(body), raw, raw + len(body), 0, len(rel), 0, flags)
    table, strings = b"", b"\0\0\0\0"
    for name, section, kind in [(f"sub_{VA:x}", 1, 0x20), *symbols]:
        table += struct.pack("<IIIhHBB", 0, len(strings), 0, section, kind, 2, 0)
        strings += name.encode() + b"\0"
    head = struct.pack("<HHIIIHH", 0x8664, len(sections), 0, pos + len(blobs), 1 + len(symbols), 0, 0)
    return head + heads + blobs + table + strings


def call(target):
    return b"\xe8" + struct.pack("<i", target - (VA + 5)) + b"\xc3"


class Compare(unittest.TestCase):
    RET = b"\xb8\xe8\0\0\0\xc3"

    def test_plain_function(self):
        r = compare(make_obj(self.RET), VA, 6, make_image(self.RET))
        self.assertEqual((r.proof, r.refs, r.linked), ("exact", "none", self.RET))

    def test_different_byte(self):
        self.assertEqual(compare(make_obj(self.RET), VA, 6, make_image(b"\xb8\xe9\0\0\0\xc3")).proof, "nomatch")

    def test_same_assembly_text_with_another_encoding_is_not_a_match(self):
        # both are "mov rax, rcx"
        self.assertEqual(compare(make_obj(b"\x48\x8b\xc1\xc3"), VA, 4, make_image(b"\x48\x89\xc8\xc3")).proof, "nomatch")

    def test_shorter_function(self):
        self.assertEqual(compare(make_obj(b"\xc3"), VA, 6, make_image(self.RET)).proof, "nomatch")

    def check_call(self, name, target=VA + 0x40):
        obj = make_obj(b"\xe8\0\0\0\0\xc3", [(1, 1, REL32)], [(name, 0, 0x20)])
        return compare(obj, VA, 6, make_image(call(target)))

    def test_named_reference(self):
        for name in (f"sub_{VA + 0x40:x}", f"?sub_{VA + 0x40:x}@@YAXXZ"):
            r = self.check_call(name)
            self.assertEqual((r.proof, r.refs, r.linked), ("exact", "proven", call(VA + 0x40)))

    def test_wrong_named_reference(self):
        self.assertEqual(self.check_call(f"sub_{VA + 0x50:x}").proof, "struct")

    def test_anonymous_reference_is_weaker(self):
        r = self.check_call("helper")
        self.assertEqual((r.proof, r.refs), ("exact", "derived"))

    def test_address_in_a_class_name_is_not_the_symbol_address(self):
        self.assertEqual(self.check_call(f"??1sub_{VA + 0x50:x}@@QEAA@XZ").refs, "derived")

    def test_reference_outside_the_image(self):
        self.assertEqual(self.check_call("helper", IMAGE_BASE + 0x900000).proof, "struct")

    def test_one_symbol_cannot_have_two_addresses(self):
        obj = make_obj(b"\xe8\0\0\0\0\xe8\0\0\0\0", [(1, 1, REL32), (6, 1, REL32)], [("helper", 0, 0x20)])
        original = b"\xe8" + struct.pack("<i", 0x40) + b"\xe8" + struct.pack("<i", 0x40)
        self.assertEqual(compare(obj, VA, 10, make_image(original)).proof, "struct")

    def test_literal_contents(self):
        load = b"\x48\x8d\x05" + struct.pack("<i", DATA_VA - (VA + 7))
        for text, proof, refs in ((b"yes\0", "exact", "proven"), (b"f\0", "struct", "")):
            obj = make_obj(b"\x48\x8d\x05\0\0\0\0", [(3, 1, REL32)], [("??_C@_03AAAAAAAA@yes@", 2, 0)], text)
            r = compare(obj, VA, 7, make_image(load, b"yes\0"))
            self.assertEqual((r.proof, r.refs), (proof, refs))

    def test_funclet_of_an_invented_parent(self):
        for name in ("?dtor$0@?0?parent@4HA", "?catch$1@?0?parent@4HA"):
            obj = make_obj(self.RET).replace(f"sub_{VA:x}".encode(), name.encode()[:13])
            self.assertEqual(compare(obj, VA, 6, make_image(self.RET)).proof, "scaffold")

    def test_wrong_body_for_another_function(self):
        other = VA + 6
        for body, proof in ((self.RET, "exact"), (b"\xb8\xe9\0\0\0\xc3", "scaffold")):
            obj = make_obj(self.RET, symbols=[(f"sub_{other:x}", 2, 0x20)], literal=body, literal_flags=0x60000020)
            self.assertEqual(compare(obj, VA, 6, make_image(self.RET * 2)).proof, proof)

    def test_absolute_address(self):
        obj = make_obj(b"\x48\xb8" + bytes(8), [(2, 1, ADDR64)], [(f"g_{DATA_VA:x}", 0, 0)])
        original = b"\x48\xb8" + struct.pack("<Q", DATA_VA)
        self.assertEqual(compare(obj, VA, 10, make_image(original)).refs, "proven")


class Rebuild(unittest.TestCase):
    CODE = b"\xb8\xe8\0\0\0\xc3"

    def setUp(self):
        self.original = make_image(self.CODE).data
        self.row = dict(va=f"{VA:#x}", name=f"sub_{VA:x}", size="6")

    def test_our_bytes_end_up_in_the_image(self):
        self.assertEqual(rebuild(self.original, [self.row], lambda n: self.CODE)[0], self.original)
        self.assertNotEqual(rebuild(self.original, [self.row], lambda n: b"\x90" * 6)[0], self.original)

    def test_overlap_and_size_errors(self):
        with self.assertRaises(ValueError):
            rebuild(self.original, [self.row], lambda n: self.CODE[:-1])
        with self.assertRaises(ValueError):
            rebuild(self.original, [self.row, dict(self.row, va=f"{VA + 2:#x}", name="other")], lambda n: self.CODE)


class Chart(unittest.TestCase):
    KNOWN = [dict(va=f"{VA:#x}", size="6", group="game"), dict(va=f"{VA + 6:#x}", size="18", group="library")]

    def test_charts_are_valid_xml(self):
        for rows in ([], [dict(va=f"{VA:#x}", size="6", proof="exact")]):
            for theme in chart.THEMES:
                ElementTree.fromstring(chart.render(self.KNOWN, rows, theme))

    def test_map_only_counts_matched_code(self):
        cells, width = chart.text_map(self.KNOWN, {f"{VA:#x}"})
        self.assertEqual((width, sum(cells)), (1, 6))


class Flags(unittest.TestCase):
    def test_only_compiler_switches(self):
        for good in ("/O2 /GS-", "/O2 /TP /GS- /EHsc /Zc:inline", "/O2 /fp:fast", "/O1 /favor:ATOM /d2SSAOptimizer-"):
            self.assertTrue(valid_flags(good), good)
        for bad in ("", "note", "/O2 & del x", "/O2|x", "/FoC:\\x.obj", "/O2 >x", "/O2 %PATH%", "@file"):
            self.assertFalse(valid_flags(bad), bad)


if __name__ == "__main__":
    unittest.main()
