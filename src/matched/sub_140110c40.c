typedef unsigned __int64 size_t;
size_t strlen(const char *);
#pragma intrinsic(strlen)
__declspec(dllimport) int isspace(int);
void sub_140110950(char *, const char *, size_t);

void sub_140110c40(char *s)
{
    char *p, *q;
    if (!s) return;
    p = s;
    while (*p && isspace(*p)) ++p;
    if (!*p) { *s = 0; return; }
    q = s + strlen(s) - 1;
    while (isspace(*q)) { *q = 0; --q; }
    sub_140110950(s, p, q - p + 2);
}
