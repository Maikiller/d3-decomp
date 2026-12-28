extern void *vt_1411b9430[];
extern void sub_140175470(void *, unsigned long long);
void *sub_140d0afe0(void **p, unsigned int f)
{
    *p = vt_1411b9430;
    if (f & 1)
        sub_140175470(p, 0x30);
    return p;
}
