extern void *g_1416c60f0;
extern void sub_1404cd1a0(void *);
extern void sub_140175470(void *, int);
void sub_1404cd200(void)
{
    void *p = g_1416c60f0;
    if (p) {
        sub_1404cd1a0(p);
        sub_140175470(p, 0x80);
    }
    g_1416c60f0 = 0;
}
