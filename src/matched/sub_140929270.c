typedef int (*Check)(void *);
int sub_140929270(char *p) {
    void *q = *(void **)(p + 0x80);
    int result = (*(Check **)q)[4](q);
    if (!result) {
        void *s = *(void **)(p + 0x70);
        if (s) (*(Check **)s)[11](s);
        return 0;
    }
    return result;
}
