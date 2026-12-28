struct G { char p[8]; int st; };
extern struct G *g_o;
extern int chk(void);
struct B { char p[0x130]; void *q; };
struct A { void *v; char p[0x18]; struct B *b; };
extern struct A *get(void);
extern void *find(void *, int, int);
extern void post(void *, int, int);
void sub_140328580(int v) {
    if (g_o) {
        if (v != -1) g_o->st = v;
        else if (!chk()) {
            void *q = get()->b->q;
            if (q && find(q, 0x14, 1)) g_o->st = 10;
            else g_o->st = 4;
        }
        post(get()->v, 0xd, 0);
    }
}
