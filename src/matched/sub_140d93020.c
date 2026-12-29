int sub_140d93050(char *, void *, int, int);
int sub_140d92f70(char *, void *);

int sub_140d93020(void **args) {
    char *p = (char *)args[0];
    void *value = args[1];
    if (*p == 0x1e)
        return sub_140d93050(p, value, 0, 0) >> 0x10;
    return sub_140d92f70(p, value);
}
