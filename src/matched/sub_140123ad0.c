void __cpuid(int *, int);
#pragma intrinsic(__cpuid)
unsigned char sub_140123ad0(void)
{
    int info[4];
    info[1] = 0;
    __cpuid(info, 1);
    return (unsigned char)(info[1] >> 24);
}
