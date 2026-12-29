void sub_1408a0b50(void *, int);
void sub_14089fa40(char *p) {
    while (*(unsigned *)(p + 0x78) > 0)
        sub_1408a0b50(*(void **)(p + 0x80), 0);
    sub_1408a0b50(p, 0);
}
