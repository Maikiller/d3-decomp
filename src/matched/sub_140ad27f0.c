typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct S { u64 a; int b, c, d; } S;
void sub_140ad27f0(S *x, S *y)
{
    if (x != y) {
        u64 a = x->a; int b = x->b, c = x->c, d = x->d;
        x->a = y->a; x->b = y->b; x->c = y->c; x->d = y->d;
        y->a = a; y->b = b; y->c = c; y->d = d;
    }
}
