int sub_14076e730(void *, int);
int sub_140736e30(int);
extern unsigned g_141707b10;
extern char ***(*g_140fc18f0)(unsigned);
void *sub_1401c47b0(void *, int);

int sub_14073a750(void *p)
{
    int id = sub_140736e30(sub_14076e730(p, 0xfffff233));
    if (id == -1)
        return 0;
    char *ctx = **g_140fc18f0(g_141707b10);
    void **slot = *(void ***)(ctx + 0x198);
    if (slot)
        return sub_1401c47b0(*slot, id) != 0;
    return 0;
}
