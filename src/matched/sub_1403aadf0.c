extern unsigned g_1416f52d4;
extern void sub_1403aad80(void *, void *);

void *sub_1403aadf0(void **p, void *a, unsigned b) {
    if (g_1416f52d4 % b)
        return *p;
    sub_1403aad80(p, a);
    return *p;
}
