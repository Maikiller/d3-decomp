extern void *vt_140fce828[];
extern void sub_140175470(void *, unsigned long long);
void *sub_140181c40(void **p, unsigned int f)
{
    *p = vt_140fce828;
    if (f & 1)
        sub_140175470(p, 0x38);
    return p;
}
