void sub_140d9fa60(void *);
int sub_140da1b00(void *,void *,int,void *);
int sub_140da0440(char *p,int n,void *arg) {
    sub_140d9fa60(p);
    return sub_140da1b00(p,*(void **)(p+0x10),n,arg);
}
