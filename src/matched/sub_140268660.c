void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_140268660(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0xed8);
    return p;
}
