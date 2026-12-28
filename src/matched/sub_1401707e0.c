extern void sub_1401703f0(int *);
void sub_1401707e0(int *p)
{
    ++p[2];
    ++p[6];
    ++*(unsigned __int64 *)p;
    if (p[2] == p[3]) sub_1401703f0(p);
}
