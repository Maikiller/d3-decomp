extern void ** sub_1401ba3b0(void);
extern void sub_1401ba4e0(char *, void *, void **);

void sub_140229ae0(char *self)
{
    void **src;
    *(void **)(self + 0xa60) = 0;
    *(int *)(self + 0xa88) = 0;
    src = sub_1401ba3b0();
    if (self + 0xa90 != (char *)src)
        sub_1401ba4e0(self + 0xa90, *src, src + 1);
    *(int *)(self + 0x12b0) = 1;
}
