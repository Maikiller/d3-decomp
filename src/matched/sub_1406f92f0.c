__declspec(dllimport) double atof(const char *);
char *sub_14017dce0(void *);
int sub_1406f92f0(void *a, void *b, void *c, float *out)
{
    *out = (float)atof(sub_14017dce0(c));
    return 1;
}
