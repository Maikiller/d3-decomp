struct Tag {};
struct It { char x[0x610]; };
extern void sub_140479320(It *, It *, Tag);
extern "C" void sub_140175be0(void *);
struct Arr {
    It *p; __int64 n, cap;
    ~Arr();
};
Arr::~Arr() { It *b = p; It *e = b + n; sub_140479320(b, e, Tag()); if (cap >= 0) { sub_140175be0(p); p = 0; } }
void sub_14047a250(Arr *a) { sub_140479320(a->p, a->p + a->n, Tag()); if (a->cap >= 0) { sub_140175be0(a->p); a->p = 0; } }
