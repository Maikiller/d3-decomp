struct __declspec(align(16)) Range { void *first, *last; Range(void *f, void *l) : first(f), last(l) {} };
struct Result { char x[0x10]; ~Result(); };
struct Result2 { void *a, *b; Result2(const Result2 &); };
extern Result2 sub_140a9c7e0(void *, void *, Range);
void sub_140a9d0e0(char *p, void *first, void *last) {
    sub_140a9c7e0(p + 8, p + 0x208, Range(first, last));
}
