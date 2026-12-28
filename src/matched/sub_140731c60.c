extern char *sub_14017dce0(void *);
__declspec(dllimport) double atof(const char *);
int sub_140731c60(void *a, void *b, void *s, float *d)
{
    *d = (float)atof(sub_14017dce0(s)) * 0.016666668f;
    return 1;
}
