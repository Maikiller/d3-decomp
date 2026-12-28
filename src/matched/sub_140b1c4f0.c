typedef unsigned __int64 size_t;
char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
__declspec(dllimport) double strtod(const char *, char **);
void sub_1409003b0(char *, size_t, const char *, int, double);
void sub_140b1c430(char *);
char *sub_140b1c4f0(double x, char *buf)
{
    volatile double y;
    if (x == 1e300 * 1e300) {
        strcpy(buf, "inf");
        return buf;
    }
    if (x == -1e300 * 1e300) {
        strcpy(buf, "-inf");
        return buf;
    }
    sub_1409003b0(buf, 0x20, "%.*g", 15, x);
    y = strtod(buf, 0);
    if (y != x)
        sub_1409003b0(buf, 0x20, "%.*g", 17, x);
    sub_140b1c430(buf);
    return buf;
}
