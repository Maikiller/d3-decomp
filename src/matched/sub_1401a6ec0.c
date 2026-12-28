extern int table[];
void sub_1401a6ec0(int i, int *p)
{
    p[4] |= 2;
    p[7] = table[4 * i + 65];
    p[4] |= 1;
    p[6] = table[4 * i + 64];
}
