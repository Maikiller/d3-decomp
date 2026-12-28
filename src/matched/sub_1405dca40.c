extern void *vt_14106e418[];
extern void sub_140175470(void *, unsigned long long);
void *sub_1405dca40(void **p, unsigned int f)
{
    *p = vt_14106e418;
    if (f & 1)
        sub_140175470(p, 0x38);
    return p;
}
