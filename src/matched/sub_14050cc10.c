typedef struct O { char p0[0xc58]; unsigned int f; } O;
int sub_14050ce30(O*); int sub_14022a020(O*); void sub_14022adf0(O*, unsigned char, void*, int);
void sub_14050cc10(O *o, unsigned char a, void *c) {
    unsigned int v; int r, b, k;
    b = sub_14050ce30(o);
    k = sub_14022a020(o);
    if (!b && k != 2) { r = 0; v = o->f & ~8u; }
    else { v = o->f | 8; r = 1; }
    o->f = v;
    sub_14022adf0(o, a, c, r);
}
