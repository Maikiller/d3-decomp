extern int sub_14017e8f0(void *);
extern void sub_14017e820(void *);
extern void sub_14017e8c0(void *);
void sub_14017eaa0(unsigned short **p)
{
    if (!sub_14017e8f0(p)) {
        if (**p == 1) sub_14017e820(p);
        else --**p;
        sub_14017e8c0(p);
    }
}
