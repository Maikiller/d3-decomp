extern "C" void *g_14146e2b8;
struct B { __int64 d[3]; B(); ~B() noexcept(false); void *sub_14017de10(void *, ...); char *sub_14017dce0(); };
struct S { char d[8]; S(void *); S(const S &); ~S(); };
struct C { S get(const float *v); };
S C::get(const float *v)
{
    return S(B().sub_14017de10(g_14146e2b8, v[0], v[1], v[2], v[3]));
}
