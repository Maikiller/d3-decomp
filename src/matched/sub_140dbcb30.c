void sub_140dc39a0(char *);
void sub_140dc3830(char *);
void sub_140175be0(char *);

void sub_140dbcb30(char *p)
{
    if (p) {
        sub_140dc39a0(p + 0x280);
        sub_140dc3830(p);
        sub_140175be0(p);
    }
}
