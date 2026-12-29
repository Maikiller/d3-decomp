void *sub_140701a20(void *, void *, int *);
void sub_14017dbf0(void *, void *);

int sub_140701260(void *p, void *q, void *out)
{
    int result = 0;
    sub_14017dbf0(out, sub_140701a20(p, q, &result));
    return result;
}
