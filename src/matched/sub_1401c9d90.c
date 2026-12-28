struct S { char p[0x40]; int flags; };
extern struct S *get(void);
extern int enabled(int, int, int);
extern void logf_(int, int, int, const char *, int, int);
void sub_1401c9d90(int f) {
    struct S *s = get();
    s->flags |= f;
    if (enabled(2, 3, 0))
        logf_(2, 3, 0, "x", f, s->flags);
}
