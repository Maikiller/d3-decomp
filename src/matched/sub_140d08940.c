void sub_140c9ea50(void *);
void sub_140c9ead0(void *);
int sub_140d08940(char *p) {
    void *lock = *(void **)(p + 0x38);
    sub_140c9ea50(lock);
    ++*(int *)(p + 0x44);
    sub_140c9ead0(lock);
    return 0;
}
