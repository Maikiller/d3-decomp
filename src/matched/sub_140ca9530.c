extern char g_141195388[];
extern void sub_14012a720(char *, char *, ...);
int sub_140ca9530(char **p, void *unused, float *out, char *str) {
    char *data = *p;
    *out = *(float *)(data + 0x218);
    if (str)
        sub_14012a720(str, g_141195388, *(float *)(data + 0x218));
    return 0;
}
