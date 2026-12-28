extern void sub_140113190(void *, void *);
extern float sub_14058cdf0(void *);
void sub_14058cd40(void *a, char *p)
{
    sub_140113190(a, p);
    if (!(*(volatile int *)(p + 8) & 0x20))
        *(float *)(p + 0x8dc) = sub_14058cdf0(p);
}
