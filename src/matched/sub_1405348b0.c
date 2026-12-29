typedef struct { int words[8]; } Data;
extern char *sub_140175460(unsigned);
char *sub_1405348b0(void *ctx, Data *src)
{
    char *p = sub_140175460(0x38);
    *(void **)p = 0;
    *(int *)(p+0x10) = 1;
    *(Data *)(p+0x18) = *src;
    return p;
}
