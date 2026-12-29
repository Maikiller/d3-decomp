extern char *g_1414150b0;
extern char g_141199140[];
extern void sub_140cbaff0(void *);
extern void sub_140c7a7e0(void *,void *,char *,int);
extern void sub_140cbcaa0(void *);
void sub_140ce1dc0(char *p) {
    void **a = (void **)(p + 0x40);
    if (*a) {
        sub_140cbaff0(*a);
        *a = 0;
    }
    void **b = (void **)(p + 0x328);
    if (*b) {
        sub_140c7a7e0(*(void **)(g_1414150b0 + 0xd8), *b, g_141199140, 0x7e);
        *b = 0;
    }
    sub_140cbcaa0(p);
}
