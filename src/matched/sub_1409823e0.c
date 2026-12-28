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
extern "C" unsigned char* fin(void*, unsigned char*);
extern "C" unsigned char* wr_s(int, void*, unsigned char*);
extern "C" unsigned char* ser_a(void*, unsigned char*);
extern "C" unsigned char* wr_t(int, void*, unsigned char*);

extern "C" unsigned char* sub_1409823e0(char* o, unsigned char* s)
{
    if (has(o, 0)) {
        void* v = *(void**)(o + 0x18);
        if (!v) v = *(void**)((char*)g_def + 0x18);
        s = wr_s(1, v, s);
    }
    for (int i = 0; i < *(int*)(o + 0x28); ++i)
        s = WriteMsg(0x12, (Msg*)get_at(o + 0x20, i), s, ser_a);
    if (has(o, 2)) {
        void* v = *(void**)(o + 0x38);
        if (!v) v = *(void**)((char*)g_def + 0x38);
        s = wr_t(3, v, s);
    }
    Sub** pp = (Sub**)(o + 8);
    if (*pp && (*pp)->b)
        return fin(pp, s);
    return s;
}
