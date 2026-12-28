extern "C" bool sub_140b721d0(void *);
extern "C" bool sub_140b72570(void **p)
{
    if (sub_140b721d0(*p)) {
        *((char *)p + 8) = 1;
        return true;
    }
    return false;
}
