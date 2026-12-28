extern "C" char *sub_14017dce0(void *);
extern "C" void sub_14013df90(char *, const char *, int *, int *, void *, void *);
extern "C" const char *g_14146e298;
#pragma code_seg(".x")
static __forceinline void scan(char *s, const char *f, int *p) { sub_14013df90(s, f, p, p + 1, 0, 0); }
#pragma code_seg()
extern "C" void sub_140185e70(void *a, void *b, int *p, void *s)
{
    scan(sub_14017dce0(s), g_14146e298, p);
}
