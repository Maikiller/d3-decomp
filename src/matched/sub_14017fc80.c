extern void *g_14146deb0;
extern void sub_14017fc20(void *);
extern void sub_140175470(void *, int);
void sub_14017fc80(void)
{
    void *p = g_14146deb0;
    if (p) {
        sub_14017fc20(p);
        sub_140175470(p, 0x58);
    }
    g_14146deb0 = 0;
}
