void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_1403bdf00(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0xb80);
    return p;
}
