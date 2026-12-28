typedef void (*VF)(void *);
extern void F(void *, void *);
extern int G(void *, void *);
extern void H(void *);
int sub_140381d70(char *self, void *x)
{
    F(self, x);
    if (!G(self, x)) {
        void *o = *(void **)(self + 0x4c0);
        if (o) (*(VF **)o)[2](o);
        *(void **)(self + 0x4c0) = 0;
        H(self);
        return 0;
    }
    return 1;
}
