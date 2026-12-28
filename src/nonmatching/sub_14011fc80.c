extern void (*convert)(__int64 *, __int64 *);
extern __int64 sub_140120110(void);
extern void sub_14011fa00(__int64);
void f(void) {
    __int64 x = sub_140120110();
    __int64 y;
    convert(&x, &y);
    sub_14011fa00(y);
}
