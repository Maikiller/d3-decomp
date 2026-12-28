extern char g_9a0, g_998;
void sub_1403e67c0(void*);
void sub_1403e67f0(void*);
void *sub_14073f020(int);
void sub_1403e6b00(void*, int, void*, void*);
void sub_1403e74b0(void*, int);
struct P { char pad[8]; int a; int b; };
void sub_1403e7050(void *x, struct P *p)
{
    void *v;
    sub_1403e67c0(&g_9a0);
    sub_1403e67f0(&g_998);
    v = sub_14073f020(p->a);
    sub_1403e6b00(&g_998, p->b, x, v);
    sub_1403e74b0(&g_998, 0x3c);
}
