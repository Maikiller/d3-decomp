struct String { char *data; unsigned __int64 size; };
struct Log { char data[0x40]; Log(int, char *, int); Log &operator<<(char *); ~Log(); };
struct Finish { void operator=(Log &); };
extern char g_141166380[], g_141166400[];
extern void sub_140af8770(void *, unsigned);
extern void sub_140af8650(void *, char *, int);
void sub_140af9560(unsigned tag, String *s, void *out) {
    sub_140af8770(out, tag * 8 | 2);
    s->size <= 0x7fffffff ? (void)0 : (Finish() = Log(3, g_141166380, 0x179) << g_141166400);
    sub_140af8770(out, (unsigned)s->size);
    sub_140af8650(out, s->data, (int)s->size);
}
