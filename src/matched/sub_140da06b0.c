extern int sub_140d8fbe0(void *, int);
extern void sub_140da0620(void *, int, int, char);

int sub_140da06b0(void *p, int a, int b)
{
    int result = sub_140d8fbe0(p, 1);
    if (!result)
        sub_140da0620(p, a, b, 1);
    return result;
}
