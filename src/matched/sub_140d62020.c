extern int sub_140d62df0(char *, int);
int sub_140d62020(char *p, int key)
{
    if (*(int *)(p + 0x8) > 0) {
        int index = sub_140d62df0(p, key);
        if (index >= 0)
            return (*(int **)(p + 0x28))[index];
    }
    return -1;
}
