void sub_1406da290(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1406da550(void *s, unsigned int f)
{
    sub_1406da290(s);
    if (f & 1) sub_140175470(s, 0x98);
    return s;
}
