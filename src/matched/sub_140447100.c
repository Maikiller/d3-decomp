extern int sub_140326f50(void);

char *sub_140447100(char *first, char *last) {
    while (first != last && *(int *)first != sub_140326f50())
        first += 0x18;
    return first;
}
