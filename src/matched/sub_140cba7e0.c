extern void *vt_141194800[];
extern void sub_140175470(void *, unsigned long long);
void *sub_140cba7e0(void **p, unsigned int f)
{
    *p = vt_141194800;
    if (f & 1)
        sub_140175470(p, 0x180);
    return p;
}
