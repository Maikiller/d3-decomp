extern int sub_14019cd20(void *);
extern void *sub_140197d90(void *);
extern void *sub_1401e64d0(void *);
extern void sub_1402e1880(void *, int);

void sub_14020c570(void *p)
{
    if (!sub_14019cd20(p)) return;
    void *item = sub_1401e64d0(sub_140197d90(p));
    if (!item) return;
    sub_1402e1880(item, 0);
}
