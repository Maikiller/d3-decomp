int sub_140172750(void);
unsigned *sub_1401c9b10(void);
unsigned sub_1406ed130(void)
{
    if (sub_140172750()) return 0;
    unsigned *p = sub_1401c9b10();
    if (p) return ~*p & 1;
    return 0;
}
