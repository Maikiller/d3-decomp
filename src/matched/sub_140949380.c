struct Sub { void* a; void* b; };
struct G { char p[0x18]; void* m18; };
extern "C" G* g_def;
extern "C" void wr1(int, int, void*);
extern "C" void wr2(int, void*, void*);
extern "C" void* get_at(void*, int);
extern "C" void fin(void*, void*);
__forceinline void put(void* s, void* v) { wr2(4, v, s); }
extern "C" void sub_140949380(char* o, void* s)
{
    if (o[0x10] & 1) {
        wr1(3, *(int*)(o + 0x30), s);
    }
    for (int i = 0; i < *(int*)(o + 0x20); ++i)
        put(s, get_at(o + 0x18, i));
    Sub** pp = (Sub**)(o + 8);
    if (*pp && (*pp)->b)
        fin(pp, s);
}
