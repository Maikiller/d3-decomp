struct Tag {};
struct It { char x[0x178]; };
extern void sub_14029fdd0(It *, It *, Tag);
extern "C" void sub_140175be0(void *);
struct Arr {
    It *p; __int64 n, cap;
    ~Arr();
};
Arr::~Arr() { It *b = p; It *e = b + n; sub_14029fdd0(b, e, Tag()); if (cap >= 0) { sub_140175be0(p); p = 0; } }
void sub_1402a2ad0(Arr *a) { sub_14029fdd0(a->p, a->p + a->n, Tag()); if (a->cap >= 0) { sub_140175be0(a->p); a->p = 0; } }
