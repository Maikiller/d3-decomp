extern void sub_140268330(char *, char *, unsigned char);

void sub_140268f80(char *self, unsigned char flag)
{
    char *data = *(char **)(self + 0xea0);
    __int64 *count = (__int64 *)(self + 0xea8);
    sub_140268330(data, data + *count * 40, flag);
    *count = 0;
    *(int *)(self + 0xe9c) = -1;
}
