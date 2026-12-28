extern void sub_14011ff80(void);
extern __int64 sub_14011fa50(void), *clockData;
extern int (*counter)(__int64 *);
__int64 f(void) {
    sub_14011ff80();
    if (((char *)clockData)[16]) {
        __int64 t;
        counter(&t);
        return t * 1000 / *clockData;
    }
    return sub_14011fa50() * 1000000;
}
