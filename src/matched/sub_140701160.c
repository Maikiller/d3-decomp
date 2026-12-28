struct E {};
struct S { char d[8]; S(const char *); S(const S &); ~S(); };
extern const char *sub_140701bd0(int a, void *b, const E &e);
S sub_140701160(int a, void *b)
{
    return S(sub_140701bd0(a, b, E()));
}
