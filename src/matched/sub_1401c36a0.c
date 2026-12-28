extern char *state;
#define scene (*(char **)(state + 0xb28))
int sub_1401c9800(void);
void sub_1401c36a0(void)
{
    char *base = state;
    int value = sub_1401c9800();
    *(int *)(*(char **)(base + 0xb28) + 0xa384) = value;
}
