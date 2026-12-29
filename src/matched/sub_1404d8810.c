bool sub_1403c60a0(int);

int sub_1404d8810(char *p)
{
    if (sub_1403c60a0(*(int *)(p + 0x2a30)))
        return *(int *)(p + 0x2a34);
    return -1;
}
