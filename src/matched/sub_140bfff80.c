typedef unsigned __int64 Size;
extern Size sub_140c1d950(char *,Size,void *), sub_140bfff00(char *,Size,void *,void *,void *);
Size sub_140bfff80(char *p,Size n,void **a,void *b,void *c,void *d) {
    Size len = sub_140c1d950(p,n,*a);
    return len + sub_140bfff00(len < n ? p + len : p,len < n ? n - len : 0,b,c,d);
}
