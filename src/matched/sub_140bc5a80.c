extern "C" void sub_140175470(void *, int);
extern "C" void *sub_140bc5a80(void *p, unsigned f)
{
    if (f & 1)
        sub_140175470(p, 0x10);
    return p;
}
