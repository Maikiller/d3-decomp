extern void sub_140c83160(void *);
extern char g_1411ba950;

char *sub_140d1f610(char *p)
{
    sub_140c83160(p);
    p[0xc4] = 1;
    *(void **)p = &g_1411ba950;
    return p;
}
