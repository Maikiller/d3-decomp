extern char *state;
#define scene (*(char **)(state + 0xb28))
void sub_1401c3590(void)
{
    char *p = scene;
    int *count = (int *)(p + 0xa338);
    if (*count && --*count == 0) *(int *)(p + 0xa334) = *(int *)(state + 0x54) + 20;
}
