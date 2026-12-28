typedef struct O { char p0[0x30]; char s[0xa30]; int lo, hi, cur; char p1[0x16b8-0xa6c]; void (*cb)(void*,int,int); } O;
void sub_140413df0(O*);
void sub_140412f30(O *o, int v, int mode) {
    int old, n;
    if (v < o->lo) n = o->lo; else n = v > o->hi ? o->hi : v;
    old = o->cur; o->cur = n;
    sub_140413df0(o);
    if (mode == 1 && o->cb) o->cb(o->s, old, o->cur);
}
