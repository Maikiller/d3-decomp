extern unsigned *sub_1401d14d0(void *, unsigned);

unsigned *sub_1401d1510(char *p, unsigned id)
{
    if (id == ~0u || (unsigned short)id >= *(unsigned *)(p + 0x100)) return 0;
    unsigned *item = sub_1401d14d0(p, id);
    return *item == id ? item : 0;
}
