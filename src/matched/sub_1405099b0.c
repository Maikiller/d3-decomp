typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
struct Str { char x[0x18]; Str(); ~Str(); void Set(const char *s); };
struct __declspec(code_seg(".text$zz")) Entry { i64 v; Str s; __forceinline Entry() : v(0) {} };
struct List { void Add(Entry &e); };
int sub_140509610(void *o, void *q, const char *n, i64 x);
int sub_1405099b0(char *o, const char *name, i64 x)
{
    u32 lim = *(u32 *)(o + 0x115c);
    if (lim && *(u32 *)(o + 0x1178) >= lim) {
        Entry e;

        if (name) e.s.Set(name);
        e.v = x;
        ((List *)(o + 0x1160))->Add(e);
        return (*(int (***)(void *))o)[0x120 / 8](o) - 1;
    }
    return sub_140509610(o, o + 0xcf8, name, x);
}
