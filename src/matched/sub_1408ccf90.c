void * sub_140773c40(void);
void * sub_140778500(int);
int sub_1408cd6f0(void *, void *, int);
int sub_1408ccf90(void) {
    void *p = sub_140773c40();
    void *q = sub_140778500(*(int *)((char *)p + 0x4));
    return sub_1408cd6f0(p, q, 0);
}
