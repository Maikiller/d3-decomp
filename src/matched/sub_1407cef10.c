struct E { int a, b, c, d; };
struct G { char p[0x940]; char *tbl; };
extern struct G *g_mgr;
struct M { char p[8]; int idx, b, c; };
void sub_1407cef10(struct M *m) {
    __int64 i = m->idx;
    struct E *e = (struct E *)(i * 16 + g_mgr->tbl);
    e->a = (int)i; e->b = m->b; e->c = m->c;
}
