char *sub_140522540(char *s)
{
    *(int *)s = -1;
    *(long long *)(s + 8) = 0;
    *(float *)(s + 0x10) = -1.0f;
    return s;
}
