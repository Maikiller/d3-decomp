extern char *state;
#define scene (*(char **)(state + 0xb28))
char *sub_1401c1550(void)
{
    char *p = scene;
    return p ? p + 0xa390 : 0;
}
