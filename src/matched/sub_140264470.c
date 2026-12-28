extern char * sub_140175460(int);

char * sub_140264470(char *self, char *src)
{
    char *p = sub_140175460(0x28);
    *(__int64 *)p = 0;
    *(int *)(p + 16) = 1;
    *(__int64 *)(p + 24) = *(__int64 *)src;
    *(int *)(p + 32) = *(int *)(src + 8);
    return p;
}
