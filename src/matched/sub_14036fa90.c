extern void *g_141672fa0;
extern void sub_14036f870(void *);
extern void sub_140175470(void *, int);
void sub_14036fa90(void)
{
    void *p = g_141672fa0;
    if (p) {
        sub_14036f870(p);
        sub_140175470(p, 0x50);
    }
    g_141672fa0 = 0;
}
