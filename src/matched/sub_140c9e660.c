int sub_140c943b0(void *, int, int), sub_140c95cd0(void *);
int sub_140c9e660(char *p) {
    if (*(void **)(p + 0x8)) {
        int result = sub_140c943b0(*(void **)(p + 0x8), 0, 0);
        if (result) return result;
        result = sub_140c95cd0(*(void **)(p + 0x8));
        if (result) return result;
        *(void **)(p + 0x8) = 0;
    }
    return 0;
}
