extern void sub_140ecb940(void *, void *, int);
extern void sub_140de6c20(void *, int);
extern void sub_140de4bc0(void *);

void sub_140de5970(char *p, void *arg, int id) {
    sub_140ecb940(*(void **)(p + 0x28), arg, id);
    sub_140de6c20(p, id);
    sub_140de4bc0(p);
}
