extern int sub_14019cd20(void *);
extern void *sub_1401983c0(void *);
typedef void (*Method)(void *, int);
void sub_1405d0530(char *p, int n) {
    if (sub_14019cd20(p+8)) {
        void *obj = sub_1401983c0(p+8);
        (*(Method **)obj)[9](obj, n);
    }
}
