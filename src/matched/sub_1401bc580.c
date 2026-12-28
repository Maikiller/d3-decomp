extern void *vt_140fe5c78[];
extern void sub_140175470(void *, unsigned long long);
void *sub_1401bc580(void **p, unsigned int f)
{
    *p = vt_140fe5c78;
    if (f & 1)
        sub_140175470(p, 0x38);
    return p;
}
