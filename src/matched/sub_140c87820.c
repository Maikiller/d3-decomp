typedef int (*GetFlags)(char *, unsigned *);

int sub_140c87820(char *p, float value)
{
    unsigned flags;
    int result = (*(GetFlags *)(*(char **)p + 0x98))(p, &flags);
    if (result)
        return result;
    if (!(flags & 0x10))
        return 0x28;
    *(float *)&flags = value;
    if ((*(volatile unsigned *)&flags & 0x7f800000) == 0x7f800000)
        return 0x1d;
    if (!(value >= 0.0f && value <= 5.0f))
        return 0x1f;
    *(float *)(p + 0xf4) = value;
    return 0;
}
