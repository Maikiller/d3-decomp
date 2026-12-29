extern "C" {
void sub_140175be0(void *);
int sub_140170f40(int, int, int);
void sub_140170df0(int, int, int, const char *, int, char *);
extern char g_1411ff960[];
}
struct Text {
    char *data;
    unsigned __int64 size;
    unsigned __int64 capacity : 63;
    unsigned __int64 local : 1;
    char storage[0x10];
    ~Text() { if (!local) sub_140175be0(data); }
};
struct Source { Text sub_140ad8e20(); };
static inline void log_it(int v, char *t) { sub_140170df0(2, 3, 0, g_1411ff960, v, t); }
struct Callback { void (*fn)(int *, void *, void *); char data[8]; };
extern "C" void sub_140dfd970(void *p, int *id, void *arg, Source *src, Callback *cb) {
    if (*id && sub_140170f40(2, 3, 0))
        log_it(*id, src->sub_140ad8e20().data);
    if (cb->fn)
        cb->fn(id, arg, (char *)cb + 0x10);
}
