struct V { virtual void del(int); };
extern "C" {
extern char *g_141809ba8;
void sub_1409d9d30(char *m)
{
    if (m != g_141809ba8) {
        V *p;
        if ((p = *(V **)(m + 0x20)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x28)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x30)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x38)) != 0) p->del(1);
    }
}
}
