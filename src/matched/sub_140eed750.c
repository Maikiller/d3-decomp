struct V { virtual void del(int); };
extern "C" {
extern char *g_141871e18;
void sub_140eed750(char *m)
{
    if (m != g_141871e18) {
        V *p;
        if ((p = *(V **)(m + 0x18)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x38)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x40)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x48)) != 0) p->del(1);
    }
}
}
