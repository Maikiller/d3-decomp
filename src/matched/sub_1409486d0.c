__forceinline bool has(char* o, int k) { return (*(unsigned int*)(o + 0x10) & (1u << k)) != 0; }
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
extern "C" void fin(void*, void*);
extern "C" void wr_u(int, int, void*);
extern "C" void wr_p(int, void*, void*);
__forceinline void put7(void* s, void* v) { wr_p(7, v, s); }
__forceinline void put9(void* s, void* v) { wr_p(9, v, s); }
__forceinline void put11(void* s, void* v) { wr_p(11, v, s); }
extern "C" void sub_1409486d0(char* o, void* s)
{
    if (has(o, 0)) {
        wr_u(2, *(int*)(o + 0x18), s);
    }
    if (has(o, 1)) {
        wr_u(3, *(int*)(o + 0x1c), s);
    }
    if (has(o, 2)) {
        wr_u(4, *(int*)(o + 0x50), s);
    }
    for (int i = 0; i < *(int*)(o + 0x28); ++i)
        put7(s, get_at(o + 0x20, i));
    for (int i = 0; i < *(int*)(o + 0x40); ++i)
        put9(s, get_at(o + 0x38, i));
    for (int i = 0; i < *(int*)(o + 0x60); ++i)
        put11(s, get_at(o + 0x58, i));
    if (has(o, 6)) {
        wr_u(12, *(int*)(o + 0x54), s);
    }
    Sub** pp = (Sub**)(o + 8);
    if (*pp && (*pp)->b)
        fin(pp, s);
}
