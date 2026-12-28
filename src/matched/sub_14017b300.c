struct S { void *p; S(); S(const S &); ~S(); };
struct X { S g(); S sub_14017b300(); };
S X::sub_14017b300()
{
    return g();
}
