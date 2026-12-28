void sub_140d3c720(void *, void **);
int sub_140cfa770(char *p)
{
    void **slot = (void **)(p + 0x198);
    *slot = 0;
    sub_140d3c720(p, slot);
    return 0;
}
