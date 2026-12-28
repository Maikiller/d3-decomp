extern char *state;
#define scene (*(char **)(state + 0xb28))
void sub_1401c3930(int x)
{
    *(int *)(scene + 0xa330) = x;
}
