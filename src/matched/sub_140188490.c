extern "C" char g_140fd1aa8[];
struct B { __int64 d[3]; B(); ~B() noexcept(false); void *sub_14017de10(void *, ...); char *sub_14017dce0(); };
struct S { char d[8]; S(void *); S(const S &); ~S(); };
struct C { S get(const unsigned char *v); };
S C::get(const unsigned char *v)
{
    return S(B().sub_14017de10(g_140fd1aa8, (((((v[3] << 8) | v[0]) << 8) | v[1]) << 8) | v[2]));
}
