void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_1401e7e70(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0x60);
    return p;
}
