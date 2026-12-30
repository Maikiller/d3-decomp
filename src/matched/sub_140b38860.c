extern char g_140fea350[];
void sub_140175be0(void*);
void* sub_140175c00(size_t, int, char*, int);
void sub_14017b820(void*, char*, size_t);
struct Text {
    char *p;
    size_t n;
    __int64 cap;
    char local[0x10];
    Text(char *s, size_t count) {
        sub_14017b820(this, s, count);
    }
    ~Text() {
        if (cap>=0) sub_140175be0(p);
    }
};
struct Capture {
    void *owner;
    Text first, second;
    Capture(void *p, Text&a, Text&b):owner(p), first(a.p, a.n), second(b.p, b.n) {
    }
};
typedef void (*Release)(Capture**, int, int);
extern Release g_140fce128[], g_14116c5b0[];
void sub_140b39df0(), sub_140b3a450(Capture**, int, int);
struct Callback {
    void(*invoke)();
    Release *ops;
    union {
        Capture *obj;
        char storage[0x18];
    };
    ~Callback() {
        if (*ops==sub_140b3a450) {
            Capture *p = obj;
            p->~Capture();
            sub_140175be0(p);
        } else (*ops)(&obj, 0, 0);
    }
};
bool sub_140113ef0(Capture*);
void sub_140b38150(void*, Callback*);
#include <new>
void sub_140b38860(void *p, Text *a, Text *b) {
    Capture c(p, *a, *b);
    Callback cb;
    if (sub_140113ef0(&c)) {
        cb.invoke = 0;
        cb.ops = g_140fce128;
    } else {
        cb.invoke = sub_140b39df0;
        cb.ops = g_14116c5b0;
        cb.obj = new(sub_140175c00(0x58, 8, g_140fea350, 0x3b)) Capture(c.owner, c.first, c.second);
    }
    sub_140b38150(p, &cb);
}
