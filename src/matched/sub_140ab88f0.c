struct Tag {};
struct It { char x[0x38]; };
extern void sub_140a817a0(It *, It *, Tag);
extern "C" void sub_140175be0(void *);
struct Arr {
    It *p; __int64 n, cap;
    ~Arr();
};
Arr::~Arr() { It *b = p; It *e = b + n; sub_140a817a0(b, e, Tag()); if (cap >= 0) { sub_140175be0(p); p = 0; } }
void sub_140ab88f0(Arr *a) { sub_140a817a0(a->p, a->p + a->n, Tag()); if (a->cap >= 0) { sub_140175be0(a->p); a->p = 0; } }
