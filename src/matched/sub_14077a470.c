extern int *sub_14077a320(char *a, int id);
int *sub_14077a470(char *a, int id)
{
    if (id != -1 && (unsigned short)id < *(unsigned int *)(a + 0x100)) {
        int *p = sub_14077a320(a, id);
        return *p != id ? 0 : p;
    }
    return 0;
}
