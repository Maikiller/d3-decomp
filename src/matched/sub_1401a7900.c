int *sub_1401a7800(void *, int);
int *F(char *pool, int key)
{
    if (key == -1 || (unsigned short)key >= *(unsigned *)(pool + 256)) return 0;
    int *entry = sub_1401a7800(pool, (unsigned short)key);
    return *entry == key ? entry : 0;
}
