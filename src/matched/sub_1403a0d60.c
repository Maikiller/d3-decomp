void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_1403a0d60(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0x1b0);
    return p;
}
