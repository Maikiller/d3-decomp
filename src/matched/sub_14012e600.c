extern char g_1414688b0[];
void sub_14013b6c0(const char *, int);
void sub_14012e600(void **p) noexcept
{
    if (*(char *)(p + 1))
        sub_14013b6c0(g_1414688b0, *(int *)*p);
}
