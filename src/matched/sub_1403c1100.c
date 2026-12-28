struct T { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void m48(int); };
extern "C" int sub_1401eadb0(void*); extern "C" int sub_1404ef840(void); extern "C" int sub_1403c0530(void*);
extern "C" char g_14152d350[]; extern "C" T *sub_1401983c0(void*); extern "C" void sub_1403c11a0(void*); extern "C" int sub_14058f1a0(void); extern "C" void sub_1403c1180(void*, int);
extern "C" int sub_1403c1100(unsigned char *o)
{
    int r = sub_1401eadb0(o);
    int s = (o[0x18] >> 2) & 1;
    if (sub_1404ef840() && !sub_1403c0530(o)) {
        sub_1401983c0(g_14152d350)->m48(s);
        if (s) { sub_1403c11a0(o); sub_1403c1180(o, sub_14058f1a0()); }
    }
    return r;
}
