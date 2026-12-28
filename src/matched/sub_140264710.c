extern void sub_140266840(void *, char *, int, int, void *);

void sub_140264710(char *self, int index, void *src)
{
    sub_140266840(*(void **)self, self + 8, *(int *)(self + 12), index, src);
}
