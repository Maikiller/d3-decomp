extern char *sub_14017dce0(void *);
__declspec(dllimport) double atof(const char *);
int sub_140732360(void *a, void *b, void *s, float *d)
{
    *d = (float)atof(sub_14017dce0(s)) * 0.5f;
    return 1;
}
