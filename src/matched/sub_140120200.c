long _InterlockedAnd(long volatile *, long);
long _InterlockedOr(long volatile *, long);
long _InterlockedCompareExchange(long volatile *, long, long);
long _InterlockedExchangeAdd(long volatile *, long);
#pragma intrinsic(_InterlockedAnd, _InterlockedOr, _InterlockedCompareExchange, _InterlockedExchangeAdd)
long sub_140120200(long m, long *p)
{
    return _InterlockedAnd(p, m);
}
