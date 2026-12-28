extern int *sub_14052c090(char *a, int id);
int *sub_14052c0d0(char *a, int id)
{
    if (id != -1 && (unsigned short)id < *(unsigned int *)(a + 0x100)) {
        int *p = sub_14052c090(a, id);
        return *p != id ? 0 : p;
    }
    return 0;
}
