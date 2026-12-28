void sub_1404d2c00(int);
void sub_1403a5300(int *p)
{
    if (*p != -1) {
        sub_1404d2c00(*p);
        *p = -1;
    }
}
