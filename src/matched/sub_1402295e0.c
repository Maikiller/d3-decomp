void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_1402295e0(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0x12b8);
    return p;
}
