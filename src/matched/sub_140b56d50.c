void sub_140b29fa0(char *, int);
void sub_140b56d50(char *p, unsigned char ch)
{
    __int64 remaining = *(char **)(p + 0x20) - *(char **)(p + 0x18);
    if (remaining < 1)
        sub_140b29fa0(p, 1);
    unsigned char *dst = *(unsigned char **)(p + 0x18);
    *(unsigned char **)(p + 0x18) = dst + 1;
    *dst = ch;
}
