extern int sub_140701fe0(int);
extern int sub_1408cb240(int, void *);
extern void sub_1407401c0(void *, int);
void sub_1407401e0(void *p, void *arg) {
    int code = sub_140701fe0(0x550);
    int result = sub_1408cb240(code, arg);
    sub_1407401c0(p, result);
}
