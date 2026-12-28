__forceinline bool has(char* o, int k) { return (*(unsigned int*)(o + 0x30) & (1u << k)) != 0; }
struct Sub { void* a; void* b; };
struct Msg { char p[0x14]; unsigned int cached; };
extern "C" char* g_def;
extern "C" void* get_at(void*, int);
extern "C" unsigned char* vslow(unsigned int, unsigned char*);
__forceinline unsigned char* WriteVarint32(unsigned int v, unsigned char* p)
{
    if (v < 0x80) { *p = (unsigned char)v; return p + 1; }
    return vslow(v, p);
}
__forceinline unsigned char* WriteMsg(unsigned char tag, Msg* m, unsigned char* p, unsigned char* (*ser)(void*, unsigned char*))
{
    *p++ = tag;
    p = WriteVarint32(m->cached, p);
    return ser(m, p);
}
__forceinline unsigned char* WriteTag(unsigned char t, unsigned char* p) { *p = t; return p + 1; }
__forceinline unsigned char* WriteFixed32(unsigned int v, unsigned char* p)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
    p[2] = (unsigned char)(v >> 16);
    p[3] = (unsigned char)(v >> 24);
    return p + 4;
}
__forceinline unsigned char* WriteStr(unsigned char t, void* v, unsigned char* p, unsigned char* (*w)(void*, unsigned char*)) { return w(v, WriteTag(t, p)); }
__forceinline unsigned char* WriteFx(unsigned char t, unsigned int v, unsigned char* p) { return WriteFixed32(v, WriteTag(t, p)); }
extern "C" void ext_ser(void*, int, int, void*);
extern "C" void fin(void*, void*);
extern "C" void wr_i(int, int, void*);
extern "C" void wr_p(int, void*, void*);
extern "C" void wr_e(int, int, void*);
extern "C" void wr_a(int, void*, void*);
extern "C" void wr_u(int, int, void*);
extern "C" void wr_b(int, unsigned char, void*);
__forceinline void put3(void* s, void* v) { wr_p(3, v, s); }
__forceinline void put4(void* s, void* v) { wr_p(4, v, s); }
extern "C" void sub_140960840(char* o, void* s)
{
    if (has(o, 0)) {
        wr_i(1, *(int*)(o + 0x38), s);
    }
    if (has(o, 1)) {
        wr_i(2, *(int*)(o + 0x3c), s);
    }
    for (int i = 0; i < *(int*)(o + 0x48); ++i)
        put3(s, get_at(o + 0x40, i));
    for (int i = 0; i < *(int*)(o + 0x60); ++i)
        put4(s, get_at(o + 0x58, i));
    if (has(o, 4)) {
        wr_i(6, *(int*)(o + 0x70), s);
    }
    if (has(o, 5)) {
        wr_e(7, *(int*)(o + 0x74), s);
    }
    if (has(o, 6)) {
        wr_a(8, *(void**)(o + 0x78), s);
    }
    if (has(o, 7)) {
        wr_a(10, *(void**)(o + 0x80), s);
    }
    if (has(o, 8)) {
        wr_u(11, *(int*)(o + 0x88), s);
    }
    if (has(o, 9)) {
        wr_b(13, *(unsigned char*)(o + 0x8c), s);
    }
    ext_ser(o + 8, 0x64, 0x2710, s);
    Sub** pp = (Sub**)(o + 0x28);
    if (*pp && (*pp)->b)
        fin(pp, s);
}
