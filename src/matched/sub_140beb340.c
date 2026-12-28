void sub_140b741b0(void *, char *, int);
void sub_140beb340(char *p) {
    char *item = *(char **)(p + 0x30);
    if (item) {
        char value = 0;
        sub_140b741b0(item + 0x30, &value, 0);
    }
}
