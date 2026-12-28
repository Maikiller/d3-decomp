typedef void (*Callback)(void);
extern int sub_14019cd20(void *);
extern void *sub_140197f00(void *);
extern void sub_14055b5e0(void), sub_14055bcd0(void), sub_14055b680(void);
extern void sub_14050af80(void *, Callback, int, int, Callback, Callback);

void sub_14055b350(void *p) {
    if (sub_14019cd20(p)) {
        void *target = sub_140197f00(p);
        Callback last = sub_14055b5e0;
        Callback first = sub_14055b680;
        sub_14050af80(target, sub_14055bcd0, 0, 0, first, last);
    }
}
