extern "C" { void sub_140b9ee50(void *, int); void sub_140bb5640(void *, int); void sub_140b7cc90(void *, unsigned char); }
extern "C" void sub_140bc34b0(char *self, unsigned char flag)
{
    int n = *(int *)(self + 0x12c);
    if (n)
        sub_140b9ee50(*(void **)(*(char **)(self + 0x10) + 0x568), n);
    *(int *)(self + 0x12c) = 0;
    sub_140bb5640(self, 1);
    sub_140b7cc90(self, flag);
}
