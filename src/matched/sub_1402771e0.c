extern void * sub_1401da580(void);
extern void * sub_1401da270(void *);
extern void sub_1403f1660(void *);
extern void sub_1401db370(void *, int);

void sub_1402771e0(void)
{
    void *p = sub_1401da580();
    sub_1403f1660(sub_1401da270(p));
    sub_1401db370(p, 0);
}
