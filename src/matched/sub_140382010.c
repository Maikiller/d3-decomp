struct LR { int pitch; void* bits; };
typedef long (*L)(void*, unsigned, unsigned, LR*, void*, unsigned);
unsigned map_face(int);
int f(void* self, void* tex, int face, unsigned level, void** bits, int* pitch, unsigned flags)
{
    unsigned d = (flags & 1) << 13;
    L lock = (*(L**)tex)[19];
    LR lr;
    if (lock(tex, map_face(face), level, &lr, 0, (flags & 2) ? (d | 0x10) : d) < 0) return 0;
    *pitch = lr.pitch;
    *bits = lr.bits;
    return 1;
}
