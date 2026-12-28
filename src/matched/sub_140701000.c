struct S { char d[8]; S(const S&); S(); ~S(); };
extern S sub_140701040(void *x, const int &t);
S sub_140701000(void *x)
{
    return sub_140701040(x, int());
}
