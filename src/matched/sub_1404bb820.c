extern char *G;
void sub_1404bb820(char *p, int v)
{
    *(int*)(p + 0xc78) = *(int*)(G + 0x20);
    *(int*)(p + 0xc7c) = v;
}
