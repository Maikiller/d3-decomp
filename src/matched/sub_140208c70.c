extern char *sub_140175460(int);

char *sub_140208c70(void)
{
    char *p = sub_140175460(25);
    *(void **)p = 0;
    *(int *)(p + 16) = 1;
    return p;
}
