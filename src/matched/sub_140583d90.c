float sub_1408885b0(void *, char *);
int sub_1405854d0(void *);
int sub_140583d90(void *p, char *q) {
    if (*(int *)(q + 0x50) != -1 && sub_1408885b0(p, q) >= 1e-6f)
        return sub_1405854d0(p);
    return 0;
}
