typedef struct P { void *a; char b[1]; } P;
typedef struct T { void *p; char b[0x208]; } T;
void sub_1401ea790(void*, T*); P *sub_1401ba3b0(void); void sub_1401ba4e0(void*, void*, void*);
void *sub_1401ea710(unsigned char *o, void *out) {
    T t;
    if (o[0x18] & 4) {
        sub_1401ea790(o, &t);
        if (t.p != sub_1401ba3b0()->a) { sub_1401ba4e0(out, t.p, t.b); return out; }
    }
    { P *s = sub_1401ba3b0(); sub_1401ba4e0(out, s->a, s->b); }
    return out;
}
