extern void *g_14166ef58;
extern void sub_1402da0b0(void *);
extern void sub_140175470(void *, int);
void sub_1402db240(void)
{
    void *p = g_14166ef58;
    if (p) {
        sub_1402da0b0(p);
        sub_140175470(p, 0x460);
    }
    g_14166ef58 = 0;
}
