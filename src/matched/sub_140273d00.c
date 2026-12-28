extern int * sub_140197e50(void);
extern void sub_1407696b0(int, int *);

void sub_140273d00(int value)
{
    int pair[2];
    int *p = sub_140197e50();
    sub_1407696b0(15, pair);
    p[176] = value * pair[1];
}
