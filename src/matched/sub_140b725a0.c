extern "C" bool sub_140b72430(void *);
extern "C" bool sub_140b725a0(void **p)
{
    if (sub_140b72430(*p)) {
        *((char *)p + 8) = 0;
        return true;
    }
    return false;
}
