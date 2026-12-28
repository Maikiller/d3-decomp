unsigned int sub_140525c50(char *s)
{
    return ~(*(unsigned int *)(s + 0xdc) >> 3) & 1;
}
