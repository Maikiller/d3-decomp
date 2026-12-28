struct S { char d[0x208]; S(unsigned __int64 n, const char *s); };
extern const char s_1ba3b0[];
S *sub_1401ba3b0(void)
{
    static S s((unsigned __int64)-1, s_1ba3b0);
    return &s;
}
