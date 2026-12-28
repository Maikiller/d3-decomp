typedef struct O { char p0[0xc58]; unsigned int f; char p1[0xd30-0xc5c]; int k; } O;
void sub_14022ad20(O*); int sub_14022a020(O*); void sub_14022adf0(O*, unsigned char, void*, int);
void sub_140229ef0(O *o, unsigned char a, void *c) {
    unsigned int v; int r;
    sub_14022ad20(o);
    if (o->k && sub_14022a020(o) == 2) { v = o->f | 8; r = 1; }
    else { r = 0; v = o->f & ~8u; }
    o->f = v;
    sub_14022adf0(o, a, c, r);
}
