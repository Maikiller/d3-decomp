typedef struct { __int64 a, b, c; __int64 pad[3]; } E;
typedef struct S { int f0; int f4; char pad[0x48]; E e[16]; } S;
extern void sub_1408b4100(S *s, void *x, int a, int b, void *c);

S *sub_1408b3d50(S *s, void *x)
{
    int i;
    for (i = 0; i < 16; i++) {
        s->e[i].a = 0;
        s->e[i].b = -1;
        s->e[i].c = 0;
    }
    s->f4 = 0;
    s->f0 = -1;
    sub_1408b4100(s, x, 0, 0, 0);
    return s;
}
