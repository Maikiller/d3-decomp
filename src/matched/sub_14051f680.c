struct T { char d[0x20]; ~T(); };
struct M { char d[0x20]; ~M(); };
extern void sub_140175470(void *, unsigned __int64);
extern void sub_1401ff7f0(void *);
extern void sub_14017db80(void *);
extern void *vt_a[], *vt_b[];
struct C { void **vt; char pad[0xa8]; void *p; };
void sub_14051f680(C *c)
{
    void *p;
    c->vt = vt_a;
    p = c->p;
    if (p) { sub_1401ff7f0(p); sub_140175470(p, 0x20); }
    c->p = 0;
    c->vt = vt_b;
    sub_14017db80((char *)c + 0x38);
    sub_14017db80((char *)c + 0x18);
}
