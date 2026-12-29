extern char *g_1416f5250;
extern void *sub_140113ee0(void *);
extern void *sub_1401757a0(int, int, void *, int);
void sub_1407cf0e0(void *arg) {
    void *v = sub_140113ee0(arg);
    char *p = g_1416f5250;
    *(void **)(p + 0x940) = sub_1401757a0(0x170, 4, v, 1);
}
