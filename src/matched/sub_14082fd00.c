extern void *g_1417a40d8;
extern void sub_14082fc10(void *);
extern void sub_140175470(void *, int);
void sub_14082fd00(void)
{
    void *p = g_1417a40d8;
    if (p) {
        sub_14082fc10(p);
        sub_140175470(p, 0x60);
    }
    g_1417a40d8 = 0;
}
