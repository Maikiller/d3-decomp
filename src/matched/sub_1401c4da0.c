extern char *state;
#define scene (*(char **)(state + 0xb28))
char *sub_1401c96b0(void);
int sub_1401c4da0(void)
{
    int *p = (int *)scene;
    if (*p == -1) return -1;
    char *base = *(char **)(sub_1401c96b0() + 0x140);
    return *(int *)(base + *p * 0xe7f0LL + 0x9c);
}
