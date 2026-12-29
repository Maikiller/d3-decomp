extern void sub_14050a5d0(char *);
void sub_14050b5f0(char *p, int value) {
    if (*(int *)(p + 0x113c) != value) {
        *(int *)(p + 0x115c) = 0;
        sub_14050a5d0(p);
        *(int *)(p + 0x113c) = value;
    }
}
