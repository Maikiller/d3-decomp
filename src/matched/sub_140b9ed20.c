void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_140b9ed20(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0x1d8);
    return p;
}
