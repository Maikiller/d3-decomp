extern int sub_14012a720(char *, const char *, ...);
extern char g_141195388[];
int sub_140ccada0(char **p, int index, float *out, char *s) {
    char *base = *p;
    switch (index) {
    case 0:
        *out = *(float *)(base + 0x21c);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x21c));
        break;
    case 1:
        *out = *(float *)(base + 0x220);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x220));
        break;
    case 2:
        *out = *(float *)(base + 0x224);
        if (s) sub_14012a720(s, g_141195388, *(float *)(base + 0x224));
    }
    return 0;
}
