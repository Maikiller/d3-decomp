extern void *sub_140198140(void *);
typedef void (*Run)(void *, void *, int);
void sub_1404ff510(char *p, void *x)
{
    void *a = sub_140198140(p + 0xa80);
    (*(Run **)a)[36](a, x, 0);
}
