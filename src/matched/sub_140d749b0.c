extern int sub_140d74910(void *, int);
extern void sub_140d749f0(void *, int);
extern int sub_140d74570(void *, int);
int sub_140d749b0(void *p, int n) {
    int result = sub_140d74910(p, n);
    if (result) return result;
    sub_140d749f0(p, n);
    return sub_140d74570(p, n);
}
