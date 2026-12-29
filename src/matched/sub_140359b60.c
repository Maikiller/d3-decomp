extern void sub_1401923b0(void *);
void sub_140359b60(char *p) {
    if (*(int *)(p + 0x80)) { sub_1401923b0(p + 0x88);
    *(int *)(p + 0x80) = 0;
    }
}
