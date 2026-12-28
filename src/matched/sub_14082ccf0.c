extern void *g_1417a40c8;
extern void sub_14082cb30(void *);
extern void sub_140175470(void *, int);
void sub_14082ccf0(void)
{
    void *p = g_1417a40c8;
    if (p) {
        sub_14082cb30(p);
        sub_140175470(p, 0x140);
    }
    g_1417a40c8 = 0;
}
