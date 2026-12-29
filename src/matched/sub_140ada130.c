typedef struct { int x[4]; } Part;
typedef struct { Part a, b, c; } Value;
extern void sub_140ad9fb0(void *, Value *);
void sub_140ada130(void *p, Part *a, Value *b) {
    Value v = { *a, b->a, b->b };
    sub_140ad9fb0(p, &v);
}
