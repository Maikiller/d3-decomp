typedef int (*Method)(void *);
extern int sub_14019cd20(void *);
extern Method **sub_140197d90(void *);
int sub_14019d6f0(void *p) {
    if (!sub_14019cd20(p))
        return 0;
    Method **obj = sub_140197d90(p);
    return (*obj)[1](obj);
}
