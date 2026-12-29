int sub_1406e83f0(void *);
int sub_1406e8f40(void);

int sub_140344de0(char *p, int check)
{
    int result = sub_1406e83f0(p + 0x78);
    if (check)
        result &= sub_1406e8f40();
    return result;
}
