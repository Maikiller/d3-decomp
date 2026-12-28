extern void sub_140175490(void *, int);
extern void *sub_1401757a0(int, int, int, int);
struct E { int a; char p[0x344]; int b; int c; __int64 d; char q[4]; int e; };
void sub_14071bf70(void *x, char *s)
{
    E *e;
    sub_140175490(s, 0x28);
    e = (E *)sub_1401757a0(0x360, 4, 0, 1);
    *(E **)(s + 0x18) = e;
    *(int *)(s + 0xc) = 0;
    *(int *)(s + 0x24) = 0x360;
    e->c = 0;
    (*(E **)(s + 0x18))->d = 0;
    (*(E **)(s + 0x18))->e = 0;
    (*(E **)(s + 0x18))->a = -1;
    (*(E **)(s + 0x18))->b = -1;
}
