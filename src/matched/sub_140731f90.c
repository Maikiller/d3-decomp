__declspec(dllimport) double atof(const char *);
char *sub_14017dce0(void *);
void sub_140731f90(void *a, void *b, float *out, void *s)
{
    *out = (float)atof(sub_14017dce0(s)) * 0.000290888216f;
}
