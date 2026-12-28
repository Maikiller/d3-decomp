extern char *state;
char *sub_1401a7800(void *, int);
int sub_1401a8790(int id)
{
    int value = *(int *)(sub_1401a7800(*(void **)(state + 0x44d0), (unsigned short)id) + 4);
    return (unsigned short)value;
}
