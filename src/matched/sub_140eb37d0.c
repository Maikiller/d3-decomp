extern "C" void sub_140eb3a70(void *, void *, void *);
extern "C" void sub_140eb45c0(void *, void *, void *, void *);
extern "C" void sub_140eb37d0(void **self, void *a, void *b)
{
    sub_140eb3a70(self, a, b);
    void *h = *self;
    if (h)
        sub_140eb45c0(self, a, h, b);
}
