struct S { int state; char pad[0x2c]; void *p; };
extern "C" S *g_14166f008;
extern "C" void *sub_1401ba3b0(void);
extern "C" void sub_1402a8480(void *);
extern "C" void sub_1403225c0(void *p) {
    S *s = g_14166f008;
    if (s) {
        s->state = 3;
        s->p = p;
    }
    sub_1402a8480(sub_1401ba3b0());
}
