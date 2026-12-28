void G(void *self, void *a, void *b);
int H(void *b, int k);
void sub_1405d89c0(char *self, void *a, void *b)
{
    G(self, a, b);
    *(int *)(self + 0x9fc) = H(b, 0xc6);
}
