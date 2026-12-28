__declspec(dllimport) __int64 _strtoi64(const char *, char **, int);
char *sub_14017dce0(void *);
int sub_1406f9320(void *a, void *b, void *c, __int64 *out)
{
    *out = _strtoi64(sub_14017dce0(c), 0, 10);
    return 1;
}
