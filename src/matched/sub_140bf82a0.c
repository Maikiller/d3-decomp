#include <utility>
struct Key {
    char d[0x18];
    Key(Key &&);
    Key &operator=(Key &&);
    ~Key();
};
struct Elem {
    Key key;
    int a, b, c;
    long long d;
    bool e;
    long long f;
    double g;
    int h, i;
};
struct Pred { char x; };
extern void sub_140bf7ce0(Elem *, long long, long long, Elem &&, Pred);
static __forceinline void pop(Elem *first, Elem *last, Pred pred) {
    Elem val = std::move(*last);
    *last = std::move(*first);
    sub_140bf7ce0(first, 0, last - first, std::move(val), pred);
}
void sub_140bf82a0(Elem *first, Elem *last, Pred pred) {
    if (last - first >= 2) {
        do {
            --last;
            pop(first, last, pred);
        } while (last - first > 1);
    }
}
