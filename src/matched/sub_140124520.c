extern int sub_1401246d0(void), minimum;
extern void sub_140124580(void);
int f(void) {
    int n = sub_1401246d0();
    sub_140124580();
    return n < minimum ? minimum : n;
}
