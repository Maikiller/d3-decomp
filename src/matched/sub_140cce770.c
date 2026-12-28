extern int sub_14012a720(char *, const char *, ...);
extern char g_141195388[];
int sub_140cce770(char **p, int index, float *out, char *s) {
    char *base = *p;
    switch (index) {
    case 0:
        *out = *(float *)(base + 0x438);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x438));
        break;
    case 1:
        *out = *(float *)(base + 0x43c);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x43c));
        break;
    case 2:
        *out = *(float *)(base + 0x440);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x440));
    }
    return 0;
}
