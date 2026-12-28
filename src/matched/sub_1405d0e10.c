void sub_140175490(void *, int);
void sub_1405d0e10(void *a, char *s)
{
    sub_140175490(s, 0x40);
    *(int *)(s + 0xc) = 0;
    *(float *)(s + 0x2c) = 1.0f;
    *(float *)(s + 0x38) = 100.0f;
}
