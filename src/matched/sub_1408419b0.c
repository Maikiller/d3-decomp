typedef struct { void *p; int a; int b; } R;
extern void sub_14076a8e0(void *, int, int, void *, R *);
extern void sub_140841930(void);
void *sub_1408419b0(void *obj, int kind) {
    R r;
    r.a = -2;
    r.b = 0;
    r.p = 0;
    sub_14076a8e0(obj, 0, 0, sub_140841930, &r);
    if (!kind)
        sub_14076a8e0(obj, 0xf, 0, sub_140841930, &r);
    return r.p;
}
