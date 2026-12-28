extern void *vt_1411991d8[];
extern void sub_140175470(void *, unsigned long long);
void *sub_140d1ad60(void **p, unsigned int f)
{
    *p = vt_1411991d8;
    if (f & 1)
        sub_140175470(p, 0xc8);
    return p;
}
