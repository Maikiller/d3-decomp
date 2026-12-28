extern void *g_14180af18;
extern void sub_140ad11e0(void *);
extern void sub_140175470(void *, int);
void sub_140ad13f0(void)
{
    void *p = g_14180af18;
    if (p) {
        sub_140ad11e0(p);
        sub_140175470(p, 0x8);
    }
    g_14180af18 = 0;
}
