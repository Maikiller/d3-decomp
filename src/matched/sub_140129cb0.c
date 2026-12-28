__declspec(dllimport) int __stdcall imp_140fc17f0(void *, void *, void *, unsigned long *, void *);
unsigned char sub_140129cb0(void *a, void *b, void *c, unsigned __int64 *out)
{
    unsigned long n;
    int r = imp_140fc17f0(a, b, c, &n, 0);
    *out = n;
    return r != 0;
}
