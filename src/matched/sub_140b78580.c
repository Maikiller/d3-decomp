extern void *vt_1411701b8[];
extern void sub_140175470(void *, unsigned long long);
void *sub_140b78580(void **p, unsigned int f)
{
    *p = vt_1411701b8;
    if (f & 1)
        sub_140175470(p, 0x40);
    return p;
}
