extern int sub_14019cd20(void *);
extern void *sub_1401983c0(void *);
extern void *sub_1401e64d0(void *);
extern void sub_14055f510(void *, void *);
void sub_14055f7b0(void *p) {
    if (sub_14019cd20(p)) {
        void *obj = sub_1401e64d0(sub_1401983c0(p));
        if (obj) sub_14055f510(obj, p);
    }
}
