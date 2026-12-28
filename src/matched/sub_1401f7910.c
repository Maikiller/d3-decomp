extern float sub_1401e2ca0(void *, void *);
extern void *sub_1401f4760(float *, void *);
extern void sub_1401160c0(void *, int, void *);

void sub_1401f7910(void *p, void **q)
{
    void *item = q[8];
    float x = sub_1401e2ca0(p, q);
    sub_1401160c0(p, 28, sub_1401f4760(&x, item));
}
