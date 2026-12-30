void sub_140d722e0(void *, void *);
void sub_140d9b230(char *p) {
    if (!*(unsigned char *)(p + 0xa4)) {
        sub_140d722e0(*(void **)(p + 0x20), *(void **)(p + 0x98));
        *(void **)(p + 0x98) = 0;
    }
    (*(void (**)(char *))(p + 0x30))(p);
}
