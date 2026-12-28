typedef long (*C)(void*, unsigned, const void*, unsigned, unsigned, float, unsigned);
void f(char* self, int color, int depth, int stencil, unsigned char* c)
{
    unsigned fl = color != 0;
    if (*(void**)(self + 0x500)) {
        if (depth) fl |= 2;
        if (stencil && (self[0x4c] & 2)) fl |= 4;
    }
    if (fl) {
        unsigned col = (((((c[0] | (c[3] << 8)) << 8) | c[1]) << 8) | c[2]);
        void* d = *(void**)(self + 0x4c8);
        (*(C**)d)[43](d, 0, 0, fl, col, 1.0f, 0);
    }
}
