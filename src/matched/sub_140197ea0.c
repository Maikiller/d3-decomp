char * sub_140194dc0(void);
void ** sub_1401ba3b0(void);
int sub_14019cd20(void *);
void sub_1401ba4e0(void *, void *, void **);
void **sub_140197ea0(void) {
    char *base = sub_140194dc0();
    void **current = sub_1401ba3b0();
    void **p = (void **)(base + 0x218);
    if (*p != *current && !sub_14019cd20(p)) {
        void **q = sub_1401ba3b0();
        if (p != q) sub_1401ba4e0(p, *q, q + 1);
    }
    return p;
}
