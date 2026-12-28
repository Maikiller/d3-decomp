void sub_140935b80(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140936520(void *s, unsigned int f)
{
    sub_140935b80(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
