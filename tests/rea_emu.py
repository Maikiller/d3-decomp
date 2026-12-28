"""Generic engine to run ONE exe function on Unicorn and compare it with ours.

Maps Diablo III64.exe once (manual PE parse, without pefile) at IMAGE_BASE
and exposes Emu.call(...) to call any function with the Windows x64 ABI:
arguments in rcx/rdx/r8/r9, in XMM0..3 (float), extras on the stack, buffers/structs
written to scratch memory, and return in eax/rax/xmm0 or read from an output
struct. Used by the differential tests (crc32, gbid, vector, quaternion, bone).
"""
import struct

IMAGE_BASE = 0x140000000
MASK64 = (1 << 64) - 1


class Emu:
    SCRATCH = 0x200000000      # input and output buffers/structs
    SCRATCH_SZ = 0x00400000
    STACK = 0x300000000
    STACK_SZ = 0x00020000
    RET = 0x3FF00000           # sentinel return address

    def __init__(self, exe_path):
        from unicorn import Uc, UC_ARCH_X86, UC_MODE_64, UC_PROT_ALL
        self.uc = Uc(UC_ARCH_X86, UC_MODE_64)
        self.uc.mem_map(self.SCRATCH, self.SCRATCH_SZ, UC_PROT_ALL)
        self.uc.mem_map(self.STACK, self.STACK_SZ, UC_PROT_ALL)
        self.uc.mem_map(self.RET & ~0xFFF, 0x1000, UC_PROT_ALL)
        self._map_pe(exe_path)

    def _map_pe(self, path):
        from unicorn import UC_PROT_ALL
        data = open(path, "rb").read()
        assert data[:2] == b"MZ", "nao e PE"
        e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
        assert data[e_lfanew:e_lfanew + 4] == b"PE\0\0", "assinatura PE"
        coff = e_lfanew + 4
        num_sections = struct.unpack_from("<H", data, coff + 2)[0]
        size_opt = struct.unpack_from("<H", data, coff + 16)[0]
        opt = coff + 20
        size_image = struct.unpack_from("<I", data, opt + 56)[0]
        span = (size_image + 0xFFF) & ~0xFFF
        self.uc.mem_map(IMAGE_BASE, span, UC_PROT_ALL)
        self.uc.mem_write(IMAGE_BASE, data[:0x400])
        sec = opt + size_opt
        for i in range(num_sections):
            off = sec + i * 40
            va = struct.unpack_from("<I", data, off + 12)[0]
            vsize = struct.unpack_from("<I", data, off + 8)[0]
            praw = struct.unpack_from("<I", data, off + 20)[0]
            rawsize = struct.unpack_from("<I", data, off + 16)[0]
            n = min(vsize, rawsize)
            if n:
                self.uc.mem_write(IMAGE_BASE + va, data[praw:praw + n])

    def call(self, func, rcx=0, rdx=0, r8=0, r9=0, xmm=None, stack=None, mem=None,
             ret="eax", ret_mem=None, with_scalar=False):
        """Calls `func`. xmm: list of (index 0..3, 16 bytes). stack: integers
        (5th argument onwards). mem: list of (address, bytes) to write beforehand.
        ret: 'eax'|'rax'|'xmm0'. ret_mem: (address, size) to read an output
        struct (takes precedence over ret). with_scalar+ret_mem: returns the tuple
        (scalar of `ret`, struct bytes) — for a function that returns AND writes."""
        from unicorn.x86_const import (UC_X86_REG_RCX, UC_X86_REG_RDX, UC_X86_REG_R8,
                                       UC_X86_REG_R9, UC_X86_REG_RSP, UC_X86_REG_EAX,
                                       UC_X86_REG_RAX, UC_X86_REG_XMM0, UC_X86_REG_XMM1,
                                       UC_X86_REG_XMM2, UC_X86_REG_XMM3)
        for addr, b in (mem or []):
            self.uc.mem_write(addr, b)
        self.uc.reg_write(UC_X86_REG_RCX, rcx & MASK64)
        self.uc.reg_write(UC_X86_REG_RDX, rdx & MASK64)
        self.uc.reg_write(UC_X86_REG_R8, r8 & MASK64)
        self.uc.reg_write(UC_X86_REG_R9, r9 & MASK64)
        xmmregs = (UC_X86_REG_XMM0, UC_X86_REG_XMM1, UC_X86_REG_XMM2, UC_X86_REG_XMM3)
        for idx, val in (xmm or []):
            self.uc.reg_write(xmmregs[idx], int.from_bytes(val, "little"))
        sp = self.STACK + 0x8000
        self.uc.mem_write(sp, struct.pack("<Q", self.RET))  # sentinel return
        for i, v in enumerate(stack or []):                 # args from the 5th (after shadow 0x20)
            self.uc.mem_write(sp + 0x28 + 8 * i, struct.pack("<Q", v & MASK64))
        self.uc.reg_write(UC_X86_REG_RSP, sp)
        self.uc.emu_start(func, self.RET)

        def scalar():
            if ret == "rax":
                return self.uc.reg_read(UC_X86_REG_RAX) & MASK64
            if ret == "xmm0":
                return self.uc.reg_read(UC_X86_REG_XMM0).to_bytes(16, "little")
            return self.uc.reg_read(UC_X86_REG_EAX) & 0xFFFFFFFF

        if ret_mem is not None:
            addr, ln = ret_mem
            membytes = bytes(self.uc.mem_read(addr, ln))
            return (scalar(), membytes) if with_scalar else membytes
        return scalar()
