extern void *g_1416c5c50;
extern void sub_14044e100(void *);
extern void sub_140175470(void *, int);
void sub_14044ea00(void)
{
    void *p = g_1416c5c50;
    if (p) {
        sub_14044e100(p);
        sub_140175470(p, 0x438);
    }
    g_1416c5c50 = 0;
}
