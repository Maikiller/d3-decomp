void sub_140528990(char *, char *);
void sub_14068cc30(char *, void **);
void sub_140697f20(char *p, char *q) {
    if (*(int *)(q + 0x30) == 1) {
        sub_140528990(p, q);
        void *value = *(void **)(q + 0x18);
        sub_14068cc30(p, &value);
    }
}
