extern void sub_14010fb00(char *, const char *, int);
void sub_14017c830(char *p, const char *src)
{
    *(void **)p = 0;
    *(void **)(p + 8) = 0;
    p[16] = 0;
    sub_14010fb00(p + 16, src, 260);
}
