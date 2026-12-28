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
extern "C" unsigned char* ser_b(void*, unsigned char*);
extern "C" unsigned char* ser_c(void*, unsigned char*);
extern "C" unsigned char* ser_d(void*, unsigned char*);
extern "C" unsigned char* ser_e(void*, unsigned char*);
extern "C" unsigned char* ser_f(void*, unsigned char*);
extern "C" unsigned char* ser_g(void*, unsigned char*);
extern "C" unsigned char* ser_h(void*, unsigned char*);
extern "C" unsigned char* ser_i(void*, unsigned char*);

extern "C" unsigned char* sub_14094abf0(char* o, unsigned char* s)
{
    if (has(o, 0)) {
        void* v = *(void**)(o + 0x18);
        if (!v) v = *(void**)((char*)g_def + 0x18);
        s = WriteMsg(0xa, (Msg*)v, s, ser_b);
    }
    if (has(o, 1)) {
        void* v = *(void**)(o + 0x20);
        if (!v) v = *(void**)((char*)g_def + 0x20);
        s = WriteMsg(0x12, (Msg*)v, s, ser_c);
    }
    if (has(o, 2)) {
        void* v = *(void**)(o + 0x28);
        if (!v) v = *(void**)((char*)g_def + 0x28);
        s = WriteMsg(0x1a, (Msg*)v, s, ser_d);
    }
    for (int i = 0; i < *(int*)(o + 0x38); ++i)
        s = WriteMsg(0x2a, (Msg*)get_at(o + 0x30, i), s, ser_e);
    for (int i = 0; i < *(int*)(o + 0x50); ++i)
        s = WriteMsg(0x32, (Msg*)get_at(o + 0x48, i), s, ser_f);
    for (int i = 0; i < *(int*)(o + 0x68); ++i)
        s = WriteMsg(0x3a, (Msg*)get_at(o + 0x60, i), s, ser_g);
    if (has(o, 6)) {
        void* v = *(void**)(o + 0x78);
        if (!v) v = *(void**)((char*)g_def + 0x78);
        s = WriteMsg(0x42, (Msg*)v, s, ser_h);
    }
    if (has(o, 7)) {
        void* v = *(void**)(o + 0x80);
        if (!v) v = *(void**)((char*)g_def + 0x80);
        s = WriteMsg(0x4a, (Msg*)v, s, ser_i);
    }
    Sub** pp = (Sub**)(o + 8);
    if (*pp && (*pp)->b)
        return fin(pp, s);
    return s;
}
