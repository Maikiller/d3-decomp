extern char g_14118a8b8[];
extern unsigned __int64 (*g_140fc25d8)(char *, char *);
int sub_140c36e60(char *p)
{
    return p[g_140fc25d8(p, g_14118a8b8)] != 0;
}
