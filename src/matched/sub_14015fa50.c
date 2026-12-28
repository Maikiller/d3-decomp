extern __int64 sub_140158d00(__int64, void *, int, int);
extern void sub_14015c010(void *, __int64);
extern void sub_14015d600(void *);
void f(__int64 *a, char *b) {
    if (a[7] < 0) {
        a[7] = sub_140158d00(((__int64 *)a[5])[18], b + 28, 0, 0);
        sub_14015c010(((char **)a[5])[13] + 16, a[7]);
    }
    sub_14015d600(a);
}
