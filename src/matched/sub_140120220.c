long _InterlockedAnd(long volatile *, long);
long _InterlockedOr(long volatile *, long);
long _InterlockedCompareExchange(long volatile *, long, long);
long _InterlockedExchangeAdd(long volatile *, long);
#pragma intrinsic(_InterlockedAnd, _InterlockedOr, _InterlockedCompareExchange, _InterlockedExchangeAdd)
unsigned char sub_140120220(long c, long n, long *p)
{
    return _InterlockedCompareExchange(p, n, c) == c;
}
