extern void *g_1416c6108;
extern void sub_1404dcc90(void *);
extern void sub_140175470(void *, int);
void sub_1404deda0(void)
{
    void *p = g_1416c6108;
    if (p) {
        sub_1404dcc90(p);
        sub_140175470(p, 0xc8);
    }
    g_1416c6108 = 0;
}
