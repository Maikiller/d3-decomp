extern void *g_14180af98;
extern void sub_140ae3f50(void *);
extern void sub_140175470(void *, int);
void sub_140aecf40(void)
{
    void *p = g_14180af98;
    if (p) {
        sub_140ae3f50(p);
        sub_140175470(p, 0xc8);
    }
    g_14180af98 = 0;
}
