typedef unsigned __int64 U;
extern "C" { void *sub_1408309c0(void *, U); void *sub_140c74374(void *, const void *, U); }
struct V { U p : 48; U t : 16; };
extern "C" unsigned char sub_14082fda0(char *L, unsigned count)
{
    char *top = *(char **)(L + 0x38) - (U)count * 0x10;
    *(char **)(L + 0x38) = top;
    void *a = *(void **)(L + 0x10);
    *(unsigned short *)(top - 2) = 4;
    if (count) {
        void *dst = sub_1408309c0(a, (U)count * 0x10);
        U v = *(U *)(top - 8);
        v &= 0xffff000000000000ULL;
        v |= (U)dst;
        *(U *)(top - 8) = v;
        sub_140c74374(dst, top, (U)count * 0x10);
    } else {
        *(U *)(top - 8) &= 0xffff000000000000ULL;
    }
    *(unsigned *)(top - 0xc) = count;
    *(unsigned *)(top - 0x10) = count;
    return 1;
}
