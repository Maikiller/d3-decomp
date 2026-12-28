extern int *sub_1401d14d0(char *a, int id);
int *sub_1401d1510(char *a, int id)
{
    if (id != -1 && (unsigned short)id < *(unsigned int *)(a + 0x100)) {
        int *p = sub_1401d14d0(a, id);
        return *p != id ? 0 : p;
    }
    return 0;
}
