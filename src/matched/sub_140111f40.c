int sub_140120230(void *);
void sub_140111fd0(void *);
void sub_1401124c0(void *);
char sub_140111f40(char *s)
{
    if (sub_140120230(s + 0x2c) <= 0) {
        sub_140111fd0(s);
        sub_1401124c0(s);
    }
    return 1;
}
