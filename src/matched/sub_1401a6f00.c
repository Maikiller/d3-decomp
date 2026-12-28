extern int table[];
void sub_1401a6f00(int i, int *p)
{
    p[4] |= 8;
    p[9] = table[4 * i + 67];
    p[4] |= 4;
    p[8] = table[4 * i + 66];
}
