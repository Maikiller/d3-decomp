extern int sub_14019cd20(void *);
extern char *sub_140197ef0(void *);
int sub_1402e4ca0(char *p)
{
    char *field = p+0x188;
    if (!sub_14019cd20(field)) return -1;
    return *(int *)(sub_140197ef0(field)+0xe88);
}
