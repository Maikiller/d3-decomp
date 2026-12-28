typedef void (*Callback)(void);
extern int sub_14019cd20(void *);
extern void *sub_140197f00(void *);
extern void sub_1405c3980(void), sub_1405c39c0(void), sub_1405c39a0(void);
extern void sub_14050af80(void *, Callback, int, int, Callback, Callback);

void sub_1405c3930(void *p) {
    if (sub_14019cd20(p)) {
        void *target = sub_140197f00(p);
        Callback last = sub_1405c3980;
        Callback first = sub_1405c39a0;
        sub_14050af80(target, sub_1405c39c0, 0, 0, first, last);
    }
}
