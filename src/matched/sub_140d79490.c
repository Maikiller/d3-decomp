void sub_140d7d9a0(void *);
void sub_140d79490(char *p) {
    void **field = (void **)(p + 0x38);
    if (*field) {
        sub_140d7d9a0(*field);
        *field = 0;
    }
}
