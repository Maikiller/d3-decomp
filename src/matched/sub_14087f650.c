typedef struct { int type; int pad[2]; int fc; int pad2[3]; int f1c; } N;
typedef struct { char pad[0x18]; N *cur; char pad2[0x320]; } It;
extern void sub_140113190(void *a, void *b);
extern void sub_140175490(void *p, int n);
extern void sub_1408b3d50(It *it, void *b);
extern void *sub_1408b3e00(It *it, int a, int b);
extern void sub_1408b3db0(It *it);

void sub_14087f650(void *a, char *b)
{
    It it;
    sub_140113190(a, b);
    int f = *(int *)(b + 8);
    *(volatile int *)(b + 0xe0) = -1;
    if (!(f & 0x20))
        *(volatile int *)(b + 0xe0) = -1;
    sub_140175490(b + 0xe4, 0x24);
    sub_1408b3d50(&it, b);
    while (sub_1408b3e00(&it, 0, -1)) {
        N *n = it.cur;
        n->f1c = -1;
        if (n->type == 3)
            *(int *)(b + 0xe4 + (__int64)n->fc * 4) = 1;
    }
    sub_1408b3db0(&it);
}
