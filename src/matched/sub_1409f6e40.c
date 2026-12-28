extern void *vt_141142788[];
extern void sub_140175470(void *, unsigned long long);
void *sub_1409f6e40(void **p, unsigned int f)
{
    *p = vt_141142788;
    if (f & 1)
        sub_140175470(p, 0x38);
    return p;
}
