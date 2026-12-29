extern void sub_140d70c60(void *,void *);
void sub_140d822d0(char *p) {
    sub_140d70c60(*(void **)(p + 0xa0), p + 0x3c8);
    *(int *)(p + 0x3c4) = 0;
}
