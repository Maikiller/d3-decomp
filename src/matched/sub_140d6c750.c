typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { u32 lo; u32 hi; } P;
void sub_140d6c750(P *a, P *b, P *r) {
    u32 lo = a->lo + b->lo;
    u32 hi = a->hi + b->hi + (lo < a->lo);
    r->hi = hi; r->lo = lo;
}
