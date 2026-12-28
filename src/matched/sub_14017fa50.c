typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void sub_140171830(int a, const char *f, int line, int d);
__declspec(noreturn) void sub_140176250(int a);
extern const char g_140fc6ead[];
__declspec(dllimport) void *HeapThing(void *p, i64 n);
void *sub_140175880(void *p, void *h, i64 n, int a);
void *sub_1401757a0(i64 n, int a, void *h, int z);
void sub_1401756f0(void *p);
struct Arr { void *data; u32 n; void *ptr; int size; u8 flags; void *h; int magic; };
static __forceinline __declspec(code_seg(".text$zz")) void *Re(Arr *a, int sz)
{
    if (a->flags & 2)
        return HeapThing(a->ptr, sz);
    {
        void *h = a->h;
        if (sz > 0) {
            if (a->ptr) return sub_140175880(a->ptr, h, sz, 4);
            return sub_1401757a0(sz, 4, h, 0);
        }
        sub_1401756f0(a->ptr);
        return 0;
    }
}
void sub_14017fa50(Arr *a, int n)
{
    int sz;
    a->n = n;
    sz = n * 8;
    if (a->magic != 0x600df00d) {
        sub_140171830(0, g_140fc6ead, 0x126, 1);
        sub_140176250(1);
    }
    if (sz != a->size) {
        a->ptr = Re(a, sz);
        a->size = sz;
    }
    a->data = a->ptr;
}
