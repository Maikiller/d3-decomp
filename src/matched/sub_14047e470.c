struct __declspec(align(8)) sub_1401ff020 { char d[0x2d0]; sub_1401ff020(); ~sub_1401ff020() { sub_1401ff980(); } void sub_1401ff980(); };
struct sub_14017db00 { char d[0x18]; sub_14017db00(); ~sub_14017db00() { sub_14017db80(); } void sub_14017db80(); };
struct sub_1407f7f90 { char d[0x30]; sub_1407f7f90(); ~sub_1407f7f90() { sub_1407f8670(); } void sub_1407f8670(); };
struct P { void *p; P() : p(0) {} };
struct Sub { sub_1401ff020 s; int f; Sub() : f(0) {} };
struct __declspec(align(16)) Ctx {
    int a;
    sub_1401ff020 s1;
    sub_14017db00 str;
    int b, c;
    sub_1407f7f90 m;
    P d, e;
    Sub sub;
    Ctx() : a(-1), b(0), c(-1) {}
};
struct Item { char x[0x320]; };
struct List { Item *data; unsigned __int64 size; };
extern void sub_14047a6d0(Ctx *, Item *);
extern void sub_1404815d0(Ctx *);
extern void sub_14047f560(Ctx *);
void sub_14047e470(void *self, int mode, List *list) {
    Ctx ctx;
    for (unsigned i = 0; i < list->size; ++i) {
        sub_14047a6d0(&ctx, list->data + i);
        switch (mode) {
        case 0:
        case 2:
            sub_1404815d0(&ctx);
            break;
        case 1:
            sub_14047f560(&ctx);
            break;
        }
    }
}
