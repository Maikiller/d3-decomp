extern int sub_140d8fbe0(void *, int);
extern void sub_140d8f400(void *, int, int, char);

int sub_140d8f470(void *p, int a, int b)
{
    int result = sub_140d8fbe0(p, 1);
    if (!result)
        sub_140d8f400(p, a, b, 1);
    return result;
}
