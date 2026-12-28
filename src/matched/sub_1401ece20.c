void sub_1401ece20(char *self, int *a, int *b)
{
    *(int *)(self + 0xa14) = a[0];
    *(int *)(self + 0xa18) = a[1];
    *(int *)(self + 0xa1c) = b[0];
    *(int *)(self + 0xa20) = b[1];
    ((void (*)(void *))(*(void ***)self)[21])(self);
}
