extern bool sub_140bae610(void *, void **);
bool sub_140bed7e0(char *p, void *x)
{
    void *a = *(void **)(p + 0x240);
    if (a) return sub_140bae610(a, &x);
    return false;
}
