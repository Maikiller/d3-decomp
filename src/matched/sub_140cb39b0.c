extern void sub_14012a720(void *, const char *, ...);

int sub_140cb39b0(char **p, int field, int *out, void *text) {
    if (field != 6)
        return 0x1f;
    char *obj = *p;
    *out = *(int *)(obj + 0x368);
    if (text)
        sub_14012a720(text, "%s", *(int *)(obj + 0x368) ? "TRUE" : "FALSE");
    return 0;
}
