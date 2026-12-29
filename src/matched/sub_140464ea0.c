extern char g_1415c6fe0[], g_1415c6bc0[], g_1415c6380[];
unsigned sub_1402a4d00(char *);
void sub_1402a5c60(unsigned, int, char *, char *);
static __forceinline void apply(unsigned h) {
    sub_1402a5c60(h, 0, g_1415c6380, g_1415c6bc0);
}
void sub_140464ea0(void) { apply(sub_1402a4d00(g_1415c6fe0)); }
