void sub_140eb3920(char *, int);
void sub_140eb35f0(char *p, int unused, int value, float scale)
{
    sub_140eb3920(p, value);
    *(float *)(p + 0x60) = scale;
}
