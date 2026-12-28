extern int sub_14075d820(void *);
extern int sub_1401c9800(void);
extern int sub_1407595f0(void *, int);

int sub_1402785e0(char *self, char *src)
{
    int delta = sub_14075d820(self);
    if (delta != -1) {
        delta -= sub_1401c9800();
        return sub_1407595f0(src, delta);
    }
    return delta;
}
