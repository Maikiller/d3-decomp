void *sub_14036fb10(void);
void sub_14051e610(void *, int);
void sub_14051e5c0(void *, void *);
void sub_140521f90(void *obj) {
    void *ctx = sub_14036fb10();
    void *node = *(void * *)((char *)ctx + 0x20);
    void *owner = *(void * *)((char *)node + 0x8);
    if (*(int *)((char *)obj + 0x2c8)) sub_14051e610(owner, *(int *)((char *)obj + 0x2c4));
    else sub_14051e5c0(owner, obj);
}
