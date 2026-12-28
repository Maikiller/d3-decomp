struct O { char p[0x18]; __int64 v; };
struct N { N *next; O *o; };
struct It {
    N *cur; N **b; N **e;
    void inc() {
        cur = cur->next;
        if (!cur) {
            while (++b < e) { cur = *b; if (cur) break; }
        }
    }
};
struct M {
    char p[0x3d8]; unsigned __int64 n; N **bk;
};
static __inline It beg(M *m)
{
    It it;
    if (m->bk) {
        it.cur = *m->bk; it.b = m->bk; it.e = m->bk + m->n;
        if (!it.cur) {
            for (it.b++; it.b < it.e; it.b++) { it.cur = *it.b; if (it.cur) break; }
        }
    } else {
        it.cur = 0; it.b = m->bk + m->n; it.e = it.b;
    }
    return it;
}
__int64 sub_140a68fe0(M *m)
{
    __int64 s = 0;
    if (m->bk) {
        for (It it = beg(m); it.cur; it.inc())
            if (it.cur->o) s += it.cur->o->v;
    }
    return s;
}
