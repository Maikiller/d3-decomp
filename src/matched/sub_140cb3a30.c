void sub_14012a720(void *, const char *, const char *);
int sub_140cb3a30(char **p, int id, int **out, int *size, void *log)
{
    if (id == 5) {
        int *field = (int *)(*p + 0x350);
        *out = field;
        *size = 4;
        if (log)
            sub_14012a720(log, "%s", *field ? "true" : "false");
    }
    return 0;
}
