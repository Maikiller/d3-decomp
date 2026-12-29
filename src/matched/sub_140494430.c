extern int sub_1401c4ca0(void *);
extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
extern void *sub_1401c47b0(void *, int);
extern float sub_14076e720(void *, int);
extern void sub_14017db80(void *) throw();
struct String {
    char data[0x18];
    ~String() { sub_14017db80(this); }
};
extern String sub_140173c20(float, int, int, int, int, int);
extern const char *sub_14017dce0(const void *);
extern int sub_140701fe0(int);
extern String sub_140701160(int, const char *);
extern String sub_140700af0(const char *, const char *, int);
extern char g_1410577c0[], g_14166ee98;
extern void sub_140297c40(void *, void *, const char *, int, int, int);
__forceinline String make_number(float v) { return sub_140173c20(v, 1, 2, 2, 2, 0); }
__forceinline String make_bonus(const char *fmt, const char *value) { return sub_140700af0(fmt, value, 0); }
void sub_140494430(void *p) {
    int id = sub_1401c4ca0(p);
    if (id == -1) return;
    void **manager = *(void ***)(**g_140fc18f0(g_141707b10) + 0x198);
    if (!manager) return;
    void *item = sub_1401c47b0(*manager, id);
    if (!item) return;
    float amount = sub_14076e720(item, 0xfffff468);
    String number = sub_140173c20(amount, 1, 2, 2, 2, 0);
    const char *value = sub_14017dce0(&number);
    const char *fmt;
    String result = sub_140700af0(fmt = sub_14017dce0(&sub_140701160(sub_140701fe0(0x2ec), g_1410577c0)), value, 0);
    sub_140297c40(&g_14166ee98, p, sub_14017dce0(&result), 1, 0, 1);
}
