extern char * sub_140175460(int);
extern void sub_14017b820(char *, void *, void *);

char * sub_140223630(char *self, char *src)
{
    char *p = sub_140175460(0x40);
    *(__int64 *)p = 0;
    *(int *)(p + 16) = 1;
    sub_14017b820(p + 24, ((void **)src)[0], ((void **)src)[1]);
    return p;
}
