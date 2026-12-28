extern int sub_14019cd20(void *);
extern void *sub_140197ef0(void *);
extern void *sub_1405003a0(void *);
extern void sub_140548540(void *);

void sub_1405494b0(void *p) {
    if (sub_14019cd20(p)) {
        void *obj = sub_1405003a0(sub_140197ef0(p));
        if (obj)
            sub_140548540(obj);
    }
}
