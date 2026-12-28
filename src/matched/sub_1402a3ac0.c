void sub_1402a2c00(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1402a3ac0(void *s, unsigned int f)
{
    sub_1402a2c00(s);
    if (f & 1) sub_140175470(s, 0x98);
    return s;
}
