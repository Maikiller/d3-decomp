extern char *g_1416c5f20;
extern void sub_1401bc220(char *, char *);
extern void **sub_14036fb10(void);
extern void sub_140373670(void *, int, int);
void sub_14048d680(char *p)
{
    char *dst = g_1416c5f20;
    if (dst) {
        sub_1401bc220(dst, p);
        sub_1401bc220(dst + 0x8, p + 0x8);
        *(int *)(dst + 0x10) = *(int *)(p + 0x10);
        *(int *)(dst + 0x14) = *(int *)(p + 0x14);
        sub_140373670(*sub_14036fb10(), 11, 0);
    }
}
