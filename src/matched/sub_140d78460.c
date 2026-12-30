extern void sub_140d76030(char *);
extern void sub_140d6d9a0(void *);
void sub_140d78460(char *p) {
    sub_140d76030(p + 0x38);
    *(void **)(p + 0x20) = 0;
    *(void **)(p + 0x28) = 0;
    sub_140d6d9a0(*(char **)(p + 0x30));
    *(void **)(p + 0x30) = 0;
}
