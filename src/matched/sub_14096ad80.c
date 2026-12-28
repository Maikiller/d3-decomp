void sub_14096ac80(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14096ad80(void *s, unsigned int f)
{
    sub_14096ac80(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
