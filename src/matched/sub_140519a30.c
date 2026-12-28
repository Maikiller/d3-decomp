void A(char *o, unsigned char a, void *x);
void B(char *o, unsigned char a, void *x);
void C(char *o, unsigned char a, void *x);
void sub_140519a30(char *o, unsigned char a, void *x)
{
    if (*(int *)(o + 0x1794) == -1 && *(int *)(o + 0x1798) == -1) {
        A(o, a, x);
        return;
    }
    B(o, a, x);
    C(o, a, x);
}
