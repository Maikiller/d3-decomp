void sub_14076e4d0(void);
void sub_14076a8e0(void *, void *, int, void (*)(void), int *);

int sub_140769430(void *p, void *q)
{
    int result = 0;
    sub_14076a8e0(p, q, 0, sub_14076e4d0, &result);
    return result;
}
