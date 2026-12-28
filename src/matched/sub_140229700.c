typedef struct P { void *a; char b[1]; } P;
int sub_14019cd20(void*); P *sub_1401ba3b0(void); void sub_1401ba4e0(void*, void*, void*);
void sub_140229700(char *o, P *a, P *b) {
    if (sub_14019cd20(a)) {
        if ((P*)(o + 0xea0) != a) sub_1401ba4e0(o + 0xea0, a->a, a->b);
        if ((P*)(o + 0x10a8) != b) sub_1401ba4e0(o + 0x10a8, b->a, b->b);
    } else {
        P *s = sub_1401ba3b0();
        if ((P*)(o + 0x10a8) != s) sub_1401ba4e0(o + 0x10a8, s->a, s->b);
    }
}
