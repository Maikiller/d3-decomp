struct S { int a; int b; int c; long long d; int e; int f; int g; long long h; };
#pragma pack(push,4)
struct R { int type; long long id; long long a; int b; int c; int d; long long e; };
#pragma pack(pop)
void sub_14087d530(struct R *p)
{
    p->type = 1;
    p->a = 0;
    p->b = 0;
    p->e = 0;
    p->id = -1;
    *(volatile int *)&p->c = -1;
    *(volatile int *)&p->d = -1;
}
