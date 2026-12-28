typedef unsigned __int64 u64;
void sub_140aa81f0(char *p, u64 *v)
{
    p[0x10] = 1;
    *(int *)(p + 0x14) = 0;
    *(u64 *)(p + 0x18) = *v;
}
