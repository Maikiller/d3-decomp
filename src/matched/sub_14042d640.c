extern char * sub_140175460(int);

char * sub_14042d640(char *self, char *src)
{
    char *p = sub_140175460(0x20);
    *(__int64 *)p = 0;
    *(int *)(p + 16) = 1;
    *(__int64 *)(p + 24) = *(__int64 *)src;
    return p;
}
