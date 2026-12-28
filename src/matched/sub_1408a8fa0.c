void sub_1408a8f30(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1408a8fa0(void *s, unsigned int f)
{
    sub_1408a8f30(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
