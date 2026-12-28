extern void *vt_141195480[];
extern void sub_140175470(void *, unsigned long long);
void *sub_140cc0520(void **p, unsigned int f)
{
    *p = vt_141195480;
    if (f & 1)
        sub_140175470(p, 0x248);
    return p;
}
