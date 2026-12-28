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
extern "C" unsigned char* fin(void*, unsigned char*);
extern "C" unsigned char* wr_b(int, unsigned char, unsigned char*);
extern "C" unsigned char* wr_s(int, void*, unsigned char*);
extern "C" unsigned char* wr_u(int, int, unsigned char*);
extern "C" unsigned char* ser_a(void*, unsigned char*);
extern "C" unsigned char* wr_t(int, void*, unsigned char*);

extern "C" unsigned char* sub_14094b510(char* o, unsigned char* s)
{
    if (has(o, 0)) {
        s = wr_b(4, *(unsigned char*)(o + 0x18), s);
    }
    if (has(o, 1)) {
        s = wr_b(5, *(unsigned char*)(o + 0x19), s);
    }
    if (has(o, 2)) {
        s = wr_b(6, *(unsigned char*)(o + 0x1a), s);
    }
    if (has(o, 3)) {
        s = wr_b(7, *(unsigned char*)(o + 0x1b), s);
    }
    if (has(o, 4)) {
        s = wr_s(8, *(void**)(o + 0x20), s);
    }
    if (has(o, 5)) {
        s = wr_u(9, *(int*)(o + 0x1c), s);
    }
    for (int i = 0; i < *(int*)(o + 0x30); ++i)
        s = WriteMsg(0x52, (Msg*)get_at(o + 0x28, i), s, ser_a);
    if (has(o, 7)) {
        unsigned int v = *(unsigned int*)(o + 0x48);
        *s = 0x58;
        s = WriteVarint32(v, s + 1);
    }
    if (has(o, 8)) {
        s = wr_t(12, *(void**)(o + 0x40), s);
    }
    Sub** pp = (Sub**)(o + 8);
    if (*pp && (*pp)->b)
        return fin(pp, s);
    return s;
}
