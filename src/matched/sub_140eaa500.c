extern void *(*g_140fc2520)(const char *, const char *);
extern const char g_140fce374[];

void **sub_140eaa500(void **p, const char *name) {
    *p = 0;
    *p = g_140fc2520(name, g_140fce374);
    return p;
}
