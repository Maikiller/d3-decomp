void sub_140560a40(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140560c00(void *s, unsigned int f)
{
    sub_140560a40(s);
    if (f & 1) sub_140175470(s, 0x230);
    return s;
}
