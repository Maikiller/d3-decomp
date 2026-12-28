struct Sub { void* a; void* b; };
struct Str { void* p; unsigned int len; };
extern "C" char* g_def;
extern "C" void* get_at(void*, int);
extern "C" int vsfb(unsigned int);
extern "C" int unk_size(void*);
__forceinline bool has(char* o, int k) { return (*(unsigned int*)(o + 0x10) & (1u << (k % 32))) != 0; }
__forceinline int VS(unsigned int v) { if (v < 0x80) return 1; return vsfb(v); }
__forceinline int I32Size(int v) { if (v < 0) return 10; return VS((unsigned int)v); }
__forceinline int StrSize(Str* s) { return VS(s->len) + s->len; }
extern "C" void dcheck(int, int, int, int, int, int);
__forceinline bool dbg() { return false; }
__forceinline unsigned int Get(char* a, int i) { if (i < 0 && i > 0) dcheck(1, 2, 3, 4, 5, 6); return (*(unsigned int**)a)[i]; }
__forceinline int MsgSize(void* m, int (*f)(void*)) { int s = f(m); return VS(s) + s; }
extern "C" int bs_a(void*);
extern "C" int bs_b(void*);
extern "C" int sub_140973160(char* o)
{
    int total = 0;
    total += 1 * *(int*)(o + 0x20);
    for (int i = 0; i < *(int*)(o + 0x20); ++i)
        total += MsgSize(get_at(o + 0x18, i), bs_a);
    total += 1 * *(int*)(o + 0x38);
    for (int i = 0; i < *(int*)(o + 0x38); ++i)
        total += MsgSize(get_at(o + 0x30, i), bs_b);
    Sub** pp = (Sub**)(o + 0x8);
    if (*pp && (*pp)->b)
        total += unk_size(pp);
    *(int*)(o + 0x14) = total;
    return total;
}
