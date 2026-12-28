typedef void (*Method)(void *, int);
extern Method **sub_1401983c0(void *);

void sub_140424910(char *p) {
    Method **obj = sub_1401983c0(p + 0x8);
    (*obj)[9](obj, 0);
    *(int *)p = -1;
}
