extern "C" char g_140fd0ffc[];
struct B { __int64 d[3]; B(); ~B() noexcept(false); void sub_14017de10(const char *, ...); char *sub_14017dce0(); };
struct S { char d[8]; S(const char *, float); S(const S &); ~S(); };
struct C { S get(const float *p); };
S C::get(const float *p)
{
    float v = *p * 57.2957763671875f;
    B b;
    b.sub_14017de10(g_140fd0ffc, v);
    return S(b.sub_14017dce0(), v);
}
