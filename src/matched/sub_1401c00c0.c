struct sub_14017db80 { char d[0x20]; ~sub_14017db80(); };
extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *);
typedef void (*Fn)(void *);
struct R { void *vt; Fn fn; int ref; int pad; char data[8]; };
struct sub_1401c00c0 : sub_14017db80 { R *p; ~sub_1401c00c0(); };
sub_1401c00c0::~sub_1401c00c0() {
    if (p) {
        if (!sub_140120230(&p->ref)) {
            R *q = p;
            Fn f = q->fn;
            f(q->data);
            sub_140175470(q);
        }
        p = 0;
    }
}
