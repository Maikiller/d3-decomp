extern "C" char *sub_14017dce0(void *);
extern "C" int sub_14013df90(char *, const char *, ...);
extern "C" const char *g_14146e298;
static __forceinline int scan(char *s, const char *f, int *p) { return sub_14013df90(s, f, p, p + 1, 0, 0); }
extern "C" int sub_140185f10(void *a, void *b, void *s, int *p)
{
    return scan(sub_14017dce0(s), g_14146e298, p) == 2;
}
