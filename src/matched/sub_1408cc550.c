char *sub_140773c40(void), *sub_140778500(int);
void sub_1408cd6f0(char *, void *, int);
static __forceinline void apply(char *p, void *value) { sub_1408cd6f0(p, value, 1); }
void sub_1408cc550(void) {
    char *p = sub_140773c40();
    apply(p, sub_140778500(*(int *)(p + 0x4)));
}
