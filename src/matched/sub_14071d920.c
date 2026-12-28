extern void *g_141707b00;
extern void sub_14071d760(void *);
extern void sub_140175470(void *, int);
void sub_14071d920(void)
{
    void *p = g_141707b00;
    if (p) {
        sub_14071d760(p);
        sub_140175470(p, 0xf8);
    }
    g_141707b00 = 0;
}
