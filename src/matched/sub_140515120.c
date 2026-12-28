struct I { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void m(int v); };
void sub_1401eacc0(void *a, int b);
void *sub_140198140(void *p);
int sub_1401f9bf0(void *p);
int sub_1401f9bc0(void *p);
I *sub_140197fb0(void *p);
void sub_140515120(char *a, int b)
{
    sub_1401eacc0(a, b);
    if (b) {
        void *o = sub_140198140(a + 0xa60);
        if (sub_1401f9bf0(o) <= sub_1401f9bc0(o))
            sub_140197fb0(a + 0xc68)->m(0);
    }
}
