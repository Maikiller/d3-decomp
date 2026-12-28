extern void sub_1401ba4e0(char *, void *, void **);

char * sub_140289ed0(char *self, void *ptr, void **src, int *key)
{
    *(void **)self = ptr;
    *(int *)(self + 12) = *key;
    sub_1401ba4e0(self + 16, *src, src + 1);
    return self;
}
