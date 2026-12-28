struct P { int a; volatile int rc; volatile int fl; };
struct S { char pad[0x28]; int fl; char p2[0x64]; volatile int cnt; };
extern int sub_140120230(volatile void *);
void sub_1406ff870(struct S *s, struct P **pp)
{
    struct P *p = *pp;
    if (!(s->fl & 0x2000) && !(p->fl & 0x100)) {
        if (!(s->fl & 2)) {
            p->rc--;
            if (p->rc == 0) s->cnt--;
        } else {
            if (!sub_140120230(&p->rc) && (s->fl & 0x200)) sub_140120230(&s->cnt);
        }
    }
    *pp = 0;
}
