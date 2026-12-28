extern char g_700, g_760;
void sub_140355d30(void*);
void sub_140358450(void*, void*, int);
void sub_140358e10(void*, void*, int);
void sub_1403593b0(void *a, int b, int c)
{
    sub_140355d30(a);
    if (b)
        sub_140358450(&g_700, a, -1);
    else
        sub_140358e10(&g_760, a, c);
}
