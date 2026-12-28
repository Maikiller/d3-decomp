struct S { char d[0x18]; S(); S(const S&); ~S(); S& Format(const char*, ...); };
S sub_1408cc1b0(int n)
{
    int q = n / 26;
    int r = n % 26;
    S s;
    char c = (char)r + 'A';
    if (q == 0)
        s.Format("%c", c);
    else
        s.Format("%c%d", c, q);
    return s;
}
