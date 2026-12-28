extern void sub_14017dac0(char *, char *);
extern void sub_14029428c(char *, char *);
extern char g_140fd9310;

char * sub_140294250(char *self, char *out, int index)
{
    char *src = *(char **)(self + 0x460 + 8 * (__int64)index);
    if (src)
        sub_14029428c(out, src);
    else
        sub_14017dac0(out, &g_140fd9310);
    return out;
}
