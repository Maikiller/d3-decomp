extern void g1(void *p);
extern void g2(void *p, const char *s, unsigned long long n);
#pragma intrinsic(strlen)
unsigned long long strlen(const char *);
void f(void *p, const char *s) {
    g1(p);
    if (s) g2(p, s, strlen(s));
    else g2(p, "(null)", 6);
}
