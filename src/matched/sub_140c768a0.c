int sub_140c81340(char *, char **, char **), sub_140c7ffc0(char *, int);
extern char *g_1414150b0;
extern char g_141193fe0[];
void sub_140c82cc0(char *, int, int), sub_140c814b0(int, int, char *, char *, char *), sub_140c7c0e0(char *);
struct Lock { char *lock; char *obj; };
static __forceinline int apply(char *p, int driver, struct Lock *l) {
    int err = sub_140c81340(p, &l->obj, &l->lock);
    if (!err) err = sub_140c7ffc0(l->obj, driver);
    return err;
}
int sub_140c768a0(char *p, int driver) {
    struct Lock l;
    int err;
    l.lock = 0;
    err = apply(p, driver, &l);
    if (err != 0 && (*(int *)(g_1414150b0 + 0x10) & 0x80)) {
        char buffer[0x100];
        sub_140c82cc0(buffer, 0x100, driver);
        sub_140c814b0(err, 1, p, g_141193fe0, buffer);
    }
    if (l.lock) sub_140c7c0e0(l.lock);
    return err;
}
