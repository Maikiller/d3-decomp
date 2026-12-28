void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_1403c3e90(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0xe78);
    return p;
}
