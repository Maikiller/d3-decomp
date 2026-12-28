typedef int (*Callback)(void *, void *);
extern bool sub_140156770(void *);
int f(void *a, char ***b) {
    if (!sub_140156770(b[1])) return 0;
    char *base = b[1][17];
    if (!base) return 0;
    return (*(Callback *)(base + *(int *)b))(base, b);
}
