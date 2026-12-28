extern int sub_14019cd20(void *);
extern void *sub_140197c40(void *);
extern void *sub_1401e64d0(void *);
extern void sub_14055e6d0(void *, void *);
void sub_14055ee50(void *p) {
    if (sub_14019cd20(p)) {
        void *obj = sub_1401e64d0(sub_140197c40(p));
        if (obj) sub_14055e6d0(obj, p);
    }
}
