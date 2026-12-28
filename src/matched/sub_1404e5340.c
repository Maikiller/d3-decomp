extern char *g_1416c6410;
char *sub_1408a6420(void *, unsigned);
void sub_1401754a0(void *, void *, unsigned);
void sub_140193bb0(void *, void *);
void sub_1404e5340(unsigned short *p)
{
    char *q = sub_1408a6420(*(void **)(g_1416c6410 + 0xe0), *p);
    sub_1401754a0(q + 0x8, p, *p);
    sub_140193bb0(g_1416c6410 + 0xb8, q);
}
