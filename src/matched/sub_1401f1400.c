extern char g_140fc6ead;
extern void sub_14017dbf0(void *, char *);
extern void sub_1401f1430(void *);

void sub_1401f1400(char *p)
{
    sub_14017dbf0(p + 8, &g_140fc6ead);
    *(void **)p = 0;
    *(int *)(p + 32) = 0;
    sub_1401f1430(p);
}
