struct V { virtual void del(int); };
extern "C" {
extern char *g_141808260;
void sub_14094ca90(char *m)
{
    if (m != g_141808260) {
        V *p;
        if ((p = *(V **)(m + 0x18)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x20)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x28)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x30)) != 0) p->del(1);
    }
}
}
