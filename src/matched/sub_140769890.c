int sub_140769890(char *a)
{
    int *p = *(int**)(a + 0x140);
    if (p)
        return *p;
    return (int)(unsigned long long)p;
}
