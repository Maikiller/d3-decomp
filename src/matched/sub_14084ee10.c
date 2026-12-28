struct V { virtual void del(int); };
extern "C" {
extern char *g_1417a88f0;
void sub_14084ee10(char *m)
{
    if (m != g_1417a88f0) {
        V *p;
        if ((p = *(V **)(m + 0x18)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x38)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x40)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x48)) != 0) p->del(1);
    }
}
}
