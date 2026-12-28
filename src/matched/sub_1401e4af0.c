void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_1401e4af0(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0x470);
    return p;
}
