char *sub_14058b500(int, int, int, int*, int*);
void sub_140364e20(int, int, int, int, int, int, int, int, int);
void sub_14058b880(void);
void sub_14058b390(int a, int b, int c, int d, int e, int f)
{
    {
        int x, y;
        char *p = sub_14058b500(a, b, c, &x, &y);
        *(int*)(p + 0x24 + (long long)d * 4) = e;
        sub_140364e20(a, b, c, 0, 0, x, d, e, f);
    }
    sub_14058b880();
}
