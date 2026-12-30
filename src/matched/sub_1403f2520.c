extern char g_1414c5b20[];
void *sub_1401983c0(void *);
void sub_140273d60(int);
void sub_140406350(void);
void sub_1403f2520(void *ctx, int active) {
    void *obj = sub_1401983c0(g_1414c5b20);
    (*(void (***)(void *, int))obj)[9](obj, active);
    if (active) sub_140273d60(1);
    else sub_140406350();
}
