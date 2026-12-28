struct S { S(); ~S(); S(const S &); S(const char *); char d[0x18]; };
extern int F(void *, S *);
extern const char g1[];
S sub_1406de5e0(void *src)
{
    S t;
    if (F(src, &t)) return S(t);
    return S(g1);
}
