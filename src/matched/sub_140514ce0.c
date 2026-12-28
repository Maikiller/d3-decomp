void *G1(void *x);
int G2(void *x);
void G3(void *self, int v, int n);
void sub_140514ce0(char *self, void *x)
{
    int v = G2(G1(x));
    G3(self, v, *(int *)(self + 0x4a0));
}
