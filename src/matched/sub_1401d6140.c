typedef struct { int type; const char *text; } Default;
extern Default g_140fe72f0[];
extern int sub_1401d84a0(void *, int, char **);
extern __declspec(dllimport) double atof(const char *);

float sub_1401d6140(void *p, int i)
{
    char *item;
    if (!sub_1401d84a0(p, i, &item)) return (float)atof(g_140fe72f0[i].text);
    return *(float *)(item + 8);
}
