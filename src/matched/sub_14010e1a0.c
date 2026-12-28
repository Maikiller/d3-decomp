long _InterlockedIncrement(long volatile *);
#pragma intrinsic(_InterlockedIncrement)
void * sub_14010e1a0(char *p)
{
    _InterlockedIncrement((long *)(p + 0x20));
    return p + 0x10;
}
