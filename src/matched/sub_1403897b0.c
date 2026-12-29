struct sub_14017db00 {
    char d[0x20];
    sub_14017db00();
    ~sub_14017db00();
};
extern "C" {
sub_14017db00 *sub_14017de10(sub_14017db00 *, const char *, ...);
void sub_14017ddb0(void *, sub_14017db00 *);
char *sub_14017dce0(void *);
unsigned sub_140115150(const char *, unsigned);
extern const char g_14104c2f0[], g_14104c2fc[];
}
struct Entry { char d[0x80]; };
struct List { Entry *data; unsigned count; };
extern "C" void sub_1403897b0(char *self, List *list, void *out, unsigned *hash) {
    for (unsigned i = 0, n = list->count; i < n; i++) {
        sub_14017ddb0(out, sub_14017de10(&sub_14017db00(), g_14104c2f0, &list->data[i], (char *)&list->data[i] + 0x40));
    }
    *hash = 0;
    *hash = sub_140115150(g_14104c2fc, *hash);
    *hash = sub_140115150(self + 0x84, *hash);
    *hash = sub_140115150(self + 0x184, *hash);
    unsigned h = *hash;
    char *s = sub_14017dce0(out);
    *hash = sub_140115150(s, h);
}
