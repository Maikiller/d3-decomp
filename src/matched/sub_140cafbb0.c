extern int sub_14012a720(char *, const char *, ...);
extern const char g_141195388[];
int sub_140cafbb0(char **ctx, int index, float *out, char *text) {
    char *p = *ctx;
    switch (index) {
    case 0:
        *out = *(float *)(p + 0x434);
        if (text) sub_14012a720(text, g_141195388, *(float *)(p + 0x434));
        break;
    case 1:
        *out = *(float *)(p + 0x438);
        if (text) sub_14012a720(text, g_141195388, *(float *)(p + 0x438));
        break;
    }
    return 0;
}
