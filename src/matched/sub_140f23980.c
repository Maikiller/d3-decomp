struct I { virtual void v0(); };
struct O { virtual I *v0(); };
struct P { virtual void v0(); virtual void v1(); virtual O *v2(int); };
extern "C" P *sub_140920bb0();
extern "C" void sub_14090d250(I *, unsigned long long, void *, int);
extern "C" void sub_140f23980(int id, void *arg)
{
    O *o = sub_140920bb0()->v2(id);
    if (o) {
        I *i = o->v0();
        if (i)
            sub_14090d250(i, 0x6f259a1380000004, arg, 0);
    }
}
