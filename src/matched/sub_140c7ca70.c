extern void *vt_141194800[];
extern void sub_140175470(void *, unsigned long long);
void *sub_140c7ca70(void **p, unsigned int f)
{
    *p = vt_141194800;
    if (f & 1)
        sub_140175470(p, 0x150);
    return p;
}
