void sub_14012a720(void *, const char *, const char *);
int sub_140ce0da0(char **p, int id, int **out, int *size, void *log)
{
    if (id == 3) {
        int *field = (int *)(*p + 0x230);
        *out = field;
        *size = 4;
        if (log)
            sub_14012a720(log, "%s", *field ? "true" : "false");
    }
    return 0;
}
