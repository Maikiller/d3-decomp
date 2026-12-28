typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N { struct N *next; char pad[0x1c]; int id; } N;
u8 sub_140126ed0(N *n, int id, void (*f)(N *, void *), void *ctx)
{
    u8 r = 0;
    for (; n; n = n->next) {
        if (n->id == id) {
            if (f)
                f(n, ctx);
            r = 1;
        }
    }
    return r;
}
