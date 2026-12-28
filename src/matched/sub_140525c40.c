unsigned int sub_140525c40(char *s)
{
    return ~(*(unsigned int *)(s + 0xdc) >> 6) & 1;
}
