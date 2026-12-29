int sub_1406ece50(void *);

int sub_140534230(char *p) {
    int r = sub_1406ece50(p);
    if (r < 0) {
        if (*(int *)(p + 0xb8) == 1)
            return *(int *)(p + 0xd0);
        return 0;
    }
    return r;
}
