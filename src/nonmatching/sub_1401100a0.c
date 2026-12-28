typedef unsigned __int64 size_t;
size_t strlen(const char *);
#pragma intrinsic(strlen)
__declspec(dllimport) int isalnum(int);
char *sub_14010fe60(const char *, const char *, size_t);

char *sub_1401100a0(const char *s, const char *pat, size_t n)
{
    const char *p = s;
    char *m;
    for (m = sub_14010fe60(s, pat, n); m; m = sub_14010fe60(p, pat, n)) {
        char after = m[strlen(pat)];
        char before = (m != s) ? m[-1] : 0;
        if ((unsigned char)after <= 0x7f && (unsigned char)before <= 0x7f) {
            int a = !after || (!isalnum(after) && after != '_');
            int b = !before || (!isalnum(before) && before != '_');
            if (a && b) return m;
        }
        ++p;
        --n;
    }
    return 0;
}
