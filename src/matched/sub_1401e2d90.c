extern void sub_1401c9820(int *);
extern void sub_140eabba0(void *, int *, float);

void sub_1401e2d90(void *p, float x)
{
    int rect[4];
    sub_1401c9820(rect);
    sub_140eabba0(p, rect, x);
}
