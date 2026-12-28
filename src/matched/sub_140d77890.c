extern int sub_140d774f0(void *, int);
extern void sub_140d778d0(void *, int);
extern int sub_140d771c0(void *, int);
int sub_140d77890(void *p, int n) {
    int result = sub_140d774f0(p, n);
    if (result) return result;
    sub_140d778d0(p, n);
    return sub_140d771c0(p, n);
}
