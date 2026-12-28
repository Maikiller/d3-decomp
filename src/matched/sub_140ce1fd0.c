extern void *vt_1411991d8[];
extern void sub_140175470(void *, unsigned long long);
void *sub_140ce1fd0(void **p, unsigned int f)
{
    *p = vt_1411991d8;
    if (f & 1)
        sub_140175470(p, 0x70);
    return p;
}
