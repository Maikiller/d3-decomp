void sub_140af82d0(void *);

void *sub_140af7540(char *p, void *v)
{
    *(void **)p = v;
    *(__int64 *)(p + 0x8) = 0;
    *(__int64 *)(p + 0x10) = 0;
    *(short *)(p + 0x18) = 0;
    sub_140af82d0(p);
    p[0x18] = 0;
    return p;
}
