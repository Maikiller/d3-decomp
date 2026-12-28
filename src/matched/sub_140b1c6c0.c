typedef long long i64;
char *f(i64 v, char *buf) {
    char *p = buf + 0x15;
    *p-- = 0;
    if (v >= 0) {
        unsigned long long u = v;
        do { *p-- = (char)(u % 10) + '0'; u /= 10; } while ((i64)u > 0);
        return p + 1;
    }
    if (v > -10) {
        *p-- = '0' - (char)v;
        *p = '-';
        return p;
    }
    v = -10 - v;
    *p-- = (char)(v % 10) + '0';
    v = v / 10 + 1;
    do { *p-- = (char)(v % 10) + '0'; v /= 10; } while (v > 0);
    *p = '-';
    return p;
}
