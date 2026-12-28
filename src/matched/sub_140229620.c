int sub_14019cd20(void *); void *sub_1401983c0(void *); void sub_140195fb0(void *, int);
typedef struct { void *a; void (*f)(void *); } F;
void sub_140229620(char *a)
{
    char *h = a + 0xea0;
    if (sub_14019cd20(h)) {
        F *f = *(F **)((char *)sub_1401983c0(h) + 8);
        if (f && f->f) f->f(h);
        sub_140195fb0(h, 1);
    }
}
