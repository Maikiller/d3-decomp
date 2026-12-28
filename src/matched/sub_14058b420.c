char *sub_14058b500(int, int, int, int*, int*);
void sub_140364e20(int, int, int, int, int, int, int, int, int);
void sub_14058b880(void);
void sub_14058b420(int *o)
{
    {
    int a, b;
    char *p = sub_14058b500(o[2], o[3], o[4], &b, &a);
    if (o[5]) *(int*)(p + 0x18) = 3;
    if (!o[5] || !a)
        sub_140364e20(o[2], o[3], o[4], o[6], o[5], b, -1, -1, 0);
    }
    sub_14058b880();
}
