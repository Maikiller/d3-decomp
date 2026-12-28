typedef struct { char pad[0x10]; int f10; unsigned int f14; char pad2[0x98]; } E;
typedef struct { char pad[0x10]; int n; char pad2[0x3c]; E *p; } B;
extern int sub_1407713d0(B *b, int a, int c);
extern void sub_14087d660(B *b);
extern void sub_1406ff980(void *a, B *b, void *c);

void sub_14087e790(void *a, B *b, void *c)
{
    int i;
    for (i = 0; i < b->n; i++) {
        E *p = b->p;
        int r = sub_1407713d0(b, -1, p[i].f10);
        unsigned int f = p[i].f14;
        p[i].f14 = !r ? (f | 0x20) : (f & ~0x20u);
    }
    sub_14087d660(b);
    sub_1406ff980(a, b, c);
}
