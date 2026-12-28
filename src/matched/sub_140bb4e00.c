extern "C" void sub_140175470(void *, int);
extern "C" void *sub_140bb4e00(void *p, unsigned f)
{
    if (f & 1)
        sub_140175470(p, 0x48);
    return p;
}
