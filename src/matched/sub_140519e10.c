void F1(void *x, int a, void *p);
int F2(void *x, int a);
void G(char *o, int id, void *x);
void sub_140519e10(char *o, int id, void *x)
{
    if (id != -1) {
        F1(x, 0x1e, o + 0xb58);
        *(int *)(o + 0xb60) = F2(x, 0x10f);
        G(o, id, x);
    }
}
