extern void *sub_1401f7cd0(void *, int **);
extern void sub_140430ce0(void *, void *);

void sub_140430b60(void *p, int value)
{
    int *key = &value;
    sub_140430ce0(p, sub_1401f7cd0((char *)p + 8, &key));
}
