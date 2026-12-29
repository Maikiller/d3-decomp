extern void *memset(void *, int, unsigned __int64);
void sub_140d760f0(void **p, void *x)
{
    memset(p, 0, 0xa0);
    *p = x;
}
