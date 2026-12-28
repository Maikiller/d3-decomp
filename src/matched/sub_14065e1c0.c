typedef struct S { int a; int b; int c; int d; int e; int f; } S;
extern void sub_14065e290(void *p, S *s);

void sub_14065e1c0(void *p, int x, int y, int z)
{
    S s;
    s.a = 1;
    s.b = y;
    s.c = 0xbb8;
    s.d = -1;
    s.e = x;
    s.f = z;
    sub_14065e290(p, &s);
}
