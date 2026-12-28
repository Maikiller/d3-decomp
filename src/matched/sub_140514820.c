void sub_140514820(char *s, char *o)
{
    *(int *)(s + 0xf58) = -1;
    *(long long *)(s + 0xf60) = *(long long *)(o + 0xb58);
}
