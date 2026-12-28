void G(void *self, void *a, void *b);
int H(void *b, int k);
void sub_140225260(char *self, void *a, void *b)
{
    G(self, a, b);
    *(int *)(self + 0xae8) = H(b, 0xc7);
}
