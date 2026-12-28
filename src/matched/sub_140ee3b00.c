struct I { virtual void v0(); };
struct O { virtual I *v0(); };
struct P { virtual void v0(); virtual void v1(); virtual O *v2(int); };
extern "C" P *sub_140920bb0();
extern "C" void sub_14090d250(I *, unsigned long long, void *, int);
extern "C" void sub_140ee3b00(int id, void *arg)
{
    O *o = sub_140920bb0()->v2(id);
    if (o) {
        I *i = o->v0();
        if (i)
            sub_14090d250(i, 0xbf8c809480000001, arg, 0);
    }
}
