void sub_140d70c60(void *, void *);
void sub_140daf470(char *p) {
    sub_140d70c60(*(void **)(p + 0xa0), p + 0x400);
    *(void **)(p + 0x408) = 0;
    *(void **)(p + 0x410) = 0;
}
