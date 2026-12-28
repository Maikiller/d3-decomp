extern char *state;
#define scene (*(char **)(state + 0xb28))
void sub_1401c3680(void)
{
    char *p = scene;
    *(int *)(p + 0xa32c) = *(int *)(state + 0x54);
    p[0xa388] = 0;
}
