void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_1401bc6a0(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0x270);
    return p;
}
