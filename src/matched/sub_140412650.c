void Dtor(void *p);
void OpDelete(void *p, unsigned __int64 n);
void *sub_140412650(void *p, unsigned int flags)
{
    Dtor(p);
    if (flags & 1)
        OpDelete(p, 0x16c8);
    return p;
}
