void sub_140a9c510(void *, void *, char **, __int64);
void sub_140a9cd20(char *p, char *end) {
    char **start = (char **)(p + 0x208);
    void *result;
    sub_140a9c510(&result, p + 8, start, end - *start);
    *start = 0;
}
