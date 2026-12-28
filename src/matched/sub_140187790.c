extern "C" char g_140fd115c[];
struct B { __int64 d[3]; B(); ~B() noexcept(false); void sub_14017de10(const char *, ...); char *sub_14017dce0(); };
struct S { char d[8]; S(const char *, float); S(const S &); ~S(); };
struct C { S get(const unsigned char *p); };
S C::get(const unsigned char *p)
{
    float v = (float)*p * 0.3921568989753723f;
    B b;
    b.sub_14017de10(g_140fd115c, v);
    return S(b.sub_14017dce0(), v);
}
