extern void sub_1403a67e0(void *, __int64 *);

void sub_1401ed240(char *p, void *q)
{
    __int64 pair = -1;
    sub_1403a67e0(q, &pair);
    *(__int64 *)(p + 0x4c4) = pair;
}
