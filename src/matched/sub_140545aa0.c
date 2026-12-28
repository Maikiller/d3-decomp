typedef void (*Callback)(void);
extern int sub_14019cd20(void *);
extern void *sub_140197f00(void *);
extern void sub_140545af0(void), sub_140545b30(void), sub_140545b10(void);
extern void sub_14050af80(void *, Callback, int, int, Callback, Callback);

void sub_140545aa0(void *p) {
    if (sub_14019cd20(p)) {
        void *target = sub_140197f00(p);
        Callback last = sub_140545af0;
        Callback first = sub_140545b10;
        sub_14050af80(target, sub_140545b30, 0, 0, first, last);
    }
}
