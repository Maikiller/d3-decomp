extern void *g_1413e0140;
void sub_140163020(int, void *, const char *, char *);
void sub_1401531e0(const char *fmt, ...) {
    char *args;
    __va_start(&args, fmt);
    sub_140163020(0, g_1413e0140, fmt, args);
}
