struct V { virtual void del(int); };
extern "C" {
extern char *g_1418721e8;
void sub_140f0b680(char *m)
{
    if (m != g_1418721e8) {
        V *p;
        if ((p = *(V **)(m + 0x18)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x20)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x28)) != 0) p->del(1);
        if ((p = *(V **)(m + 0x30)) != 0) p->del(1);
    }
}
}
