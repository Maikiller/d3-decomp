unsigned int sub_140520ea0(char *s)
{
    unsigned int f = *(int *)(s + 0x6c) ? 0 : 0x100;
    return *(int *)(s + 0x1c) ? f | 0x100000 : f;
}
