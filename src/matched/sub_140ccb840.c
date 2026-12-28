extern void sub_14012a720(void *, const char *, ...);

int sub_140ccb840(char **p, int field, int *out, void *text) {
    if (field != 3)
        return 0x1f;
    char *obj = *p;
    *out = *(int *)(obj + 0x2a4);
    if (text)
        sub_14012a720(text, "%s", *(int *)(obj + 0x2a4) ? "Linked" : "Independent");
    return 0;
}
