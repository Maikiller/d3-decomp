extern char *state;
#define scene (*(char **)(state + 0xb28))
void sub_1401c2eb0(void)
{
    *(int *)(scene + 0xa338) = 2;
}
