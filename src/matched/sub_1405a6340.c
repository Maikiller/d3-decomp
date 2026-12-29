void sub_1405a62f0(void *, int);
void sub_1405a6610(void *);
void sub_1405a6a60(void *, int);
void sub_1405a69b0(void *);
void sub_1405a6340(void *p, int n) {
    *(int *)p = n;
    sub_1405a62f0(p, n);
    sub_1405a6610(p);
    sub_1405a6a60(p, -1);
    sub_1405a69b0(p);
}
