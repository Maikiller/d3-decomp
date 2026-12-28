

void sub_14022ac10(char *self, int *src)
{
    *(int *)(self + 0xcbc) = *src;
    *(int *)(self + 0xc08) = *src;
    (*(void (***)(char *, int, int, int))self)[41](self, *(int *)(self + 0xcf4), 1, 0);
}
