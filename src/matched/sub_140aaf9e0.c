typedef unsigned __int64 u64;
typedef struct B { int a; char b; } B;
typedef struct R { u64 x; int a; char b; } R;
R *sub_140aaf9e0(R *r, u64 *x, B *b)
{
    r->x = *x;
    r->a = b->a;
    r->b = b->b;
    return r;
}
