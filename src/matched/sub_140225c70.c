int sub_1402288d0(void *, char **, int); void sub_1403c0ac0(void *); void sub_14020eb00(void); void sub_1401fb6a0(void *, char *, int);
void sub_140225c70(void *a, char *s, int c)
{
    if (*s == '/') {
        if (sub_1402288d0(a, &s, 1)) sub_1403c0ac0(a);
    } else
        sub_14020eb00();
    sub_1401fb6a0(a, s, c);
}
