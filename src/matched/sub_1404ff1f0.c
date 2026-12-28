void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_1404ff1f0(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0xc88);
    return p;
}
