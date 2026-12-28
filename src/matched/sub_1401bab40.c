extern char *state;
void sub_1401bb940(void);
void sub_1401bab40(int x)
{
    *(int *)(*(char **)(state + 0xb08) + 0x26ac) = x;
    sub_1401bb940();
}
