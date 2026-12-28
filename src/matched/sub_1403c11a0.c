int G(void *p);
void H(void *a, void *b, int n, bool f);
void sub_1403c11a0(char *self)
{
    int r = G(self);
    H(self + 0x30, self + 0x498, 8, r != 0);
}
