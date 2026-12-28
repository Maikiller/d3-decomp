extern unsigned *bits;
void sub_14018dd10(int x)
{
    if (x) *bits |= 256;
    else *bits &= ~256u;
}
