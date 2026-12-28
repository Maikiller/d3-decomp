extern char g_1415a36a0;
extern void *sub_140197e00(void *);
extern void *sub_1401f9da0(void *);
extern int sub_14019f6b0(void *);
extern void sub_1401fb570(void *, int, int);
extern void sub_14047c190(void);
void sub_14047c400(void) {
    void *obj = sub_140197e00(&g_1415a36a0);
    int count = sub_14019f6b0(sub_1401f9da0(obj));
    if (count > 0) sub_1401fb570(obj, 0, count);
    sub_14047c190();
}
