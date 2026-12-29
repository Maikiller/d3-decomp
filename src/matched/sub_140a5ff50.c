extern "C" void sub_1404badf0(void *);
struct Pr { };
struct P { void *a; void *b;
    P(P &&o) : a(o.a), b(o.b) { o.a = 0; o.b = 0; }
    ~P() { if (b) sub_1404badf0(b); } };
extern "C" void sub_140a600d0(P *first, __int64 bottom, __int64 hole, P *val, Pr pred);
extern "C" void sub_140a5ff50(P *first, P *last, Pr pred)
{
    if (last - first >= 2) {
        __int64 n = last - first;
        --last;
        P v = static_cast<P &&>(*last);
        sub_140a600d0(first, n - 1, 0, &v, pred);
    }
}
