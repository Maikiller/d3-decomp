extern int sub_14012a720(char *, const char *, ...);
extern char g_141195388[];
int sub_140ca8930(char **p, int index, float *out, char *s) {
    char *base = *p;
    switch (index) {
    case 0:
        *out = *(float *)(base + 0x8274);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x8274));
        break;
    case 1:
        *out = *(float *)(base + 0x8278);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x8278));
        break;
    case 2:
        *out = *(float *)(base + 0x8270);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x8270));
    }
    return 0;
}
