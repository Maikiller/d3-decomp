extern void sub_1401923b0(char *);

void sub_140297150(char *self)
{
    for (unsigned i = 0; i < 3; ++i)
        sub_1401923b0(self + 8 * (i + 1));
    sub_1401923b0(self + 40);
    sub_1401923b0(self + 48);
    *(int *)self = 0;
}
