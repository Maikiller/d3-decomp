struct Sub { void* a; void* b; };
struct G { char p[0x18]; void* m18; };
extern "C" G* g_def;
extern "C" void wr1(int, void*, void*);
extern "C" void wr2(int, void*, void*);
extern "C" void* get_at(void*, int);
extern "C" void fin(void*, void*);
__forceinline void put(void* s, void* v) { wr2(2, v, s); }
extern "C" void sub_1409529b0(char* o, void* s)
{
    if (o[0x10] & 1) {
        void* v = *(void**)(o + 0x18);
        if (!v) v = g_def->m18;
        wr1(1, v, s);
    }
    for (int i = 0; i < *(int*)(o + 0x28); ++i)
        put(s, get_at(o + 0x20, i));
    Sub** pp = (Sub**)(o + 8);
    if (*pp && (*pp)->b)
        fin(pp, s);
}
