struct Tag {};
extern void *vt_14103be58[];
extern void sub_1402690d0(void *a, int b);
extern void sub_14017db80(void *p);
extern void sub_140268330(char *a, char *b, Tag t);
extern void sub_140175be0(void *p);
extern void sub_1401eb090(void *a);

void sub_140268560(char *a)
{
    Tag t;
    *(void **)a = vt_14103be58;
    if (*(int *)(a + 0xa70))
        sub_1402690d0(a, 0);
    sub_14017db80(a + 0xeb8);
    sub_140268330(*(char **)(a + 0xea0), *(char **)(a + 0xea0) + *(__int64 *)(a + 0xea8) * 0x28, t);
    if (*(__int64 *)(a + 0xeb0) >= 0) {
        sub_140175be0(*(void **)(a + 0xea0));
        *(void **)(a + 0xea0) = 0;
    }
    sub_1401eb090(a);
}
