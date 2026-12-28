extern int sub_1406ec160(void);
extern int sub_1401d00f0(void);
extern void sub_140251eec(int, int);

void sub_140251ec0(int value)
{
    int enabled = 1;
    int mode = value != 0;
    if (!mode && sub_1406ec160() && sub_1401d00f0())
        enabled = 0;
    sub_140251eec(enabled, mode);
}
