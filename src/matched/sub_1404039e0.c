void sub_140403860(void);
void sub_140402320(int);
extern char g_1414d1af0;
struct S { void sub_140514d10(unsigned int, int); };
S *sub_140197f80(void *);
__forceinline void K(S *s, unsigned int a = 0xffffffff, int b = 0) { s->sub_140514d10(a, b); }
void sub_1404039e0(void) {
    sub_140403860();
    sub_140402320(-1);
    K(sub_140197f80(&g_1414d1af0));
}
