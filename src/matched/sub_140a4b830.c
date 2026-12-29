extern int sub_140a4aee0(void *, int);
extern void sub_140a46490(void *, int *, void *, int);
void sub_140a4b830(void *p, int *src) {
    if (!sub_140a4aee0(p, *src * 0x38))
        sub_140a46490(p, src, p, 0);
}
