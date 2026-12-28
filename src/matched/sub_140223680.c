extern char * sub_140175460(int);

char * sub_140223680(char *self, char *src)
{
    char *p = sub_140175460(0x1c);
    *(__int64 *)p = 0;
    *(int *)(p + 16) = 1;
    *(int *)(p + 24) = *(int *)src;
    return p;
}
