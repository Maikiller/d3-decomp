struct Filter { __int64 (**ops)(struct Filter *, char *, char *, unsigned __int64, int *); struct Filter *next; char state[0x14]; unsigned char connected;
};
void sub_140c431c0(char *, char *);
extern char g_14118bc78[];
__int64 sub_140c42e60(char *p, int i, char *data, unsigned __int64 n, int *error) {
    char *q = *(char **)(p + 0x20);
    struct Filter *f = ((struct Filter **)(q + 0x1d8))[i];
    while (f) {
        if (f->connected) return f->ops[9](f, p, data, n, error);
        f = f->next;
    }
    sub_140c431c0(p, g_14118bc78);
    *error = 2;
    return -1;
}
