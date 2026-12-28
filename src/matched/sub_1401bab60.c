extern char *state;
int *sub_14019f4e0(void);
void sub_1401bb940(void);
void sub_1401bab60(int x)
{
    char *p = state;
    if (sub_14019f4e0()[12]) { *(int *)(*(char **)(p + 0xb08) + 0x26a8) = x;
    sub_1401bb940();
    }
}
