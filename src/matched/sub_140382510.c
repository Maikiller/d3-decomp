typedef long (*GC)(void*, void*);
typedef unsigned (*AV)(void*);
struct Out { unsigned flags, a, b, c; };
#define U(o) (*(unsigned*)(caps + (o)))
void f(char* self, Out* out)
{
    unsigned char caps[0x130];
    void* dev = *(void**)(self + 0x4c8);
    (*(GC*)(*(char**)dev + 0x38))(dev, caps);
    out->flags = 0;
    if (caps[0x18] & 1) out->flags |= 4;
    unsigned c2 = U(0xc);
    if (c2 & 0x20000) out->flags |= 1;
    if (c2 & 0x100000) out->flags |= 2;
    unsigned m = U(0x58) < U(0x5c) ? U(0x58) : U(0x5c);
    if (m >= 0x1000) {
        void* d = *(void**)(self + 0x4c8);
        if (((*(AV*)(*(char**)d + 0x20))(d) & 0xfff00000) >= 0x20000000) out->flags |= 8;
    }
    out->a = U(0xbc);
    out->c = U(0xf0);
    out->b = 0;
    if (U(0x24) & 0x20000) out->b = U(0x6c);
}
