void *sub_1403c5bd0(int);
void sub_1403c4ca0(void *);
void sub_140522ab0(char *p) {
    void *obj = sub_1403c5bd0(*(int *)(p + 0x2b0));
    if (obj) sub_1403c4ca0(obj);
    *(int *)(p + 0x2b0) = -1;
}
