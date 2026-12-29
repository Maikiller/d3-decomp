typedef __int64 i64;
struct sub_140843580 { char d[0x38]; ~sub_140843580(); };
struct E : sub_140843580 { E(E &o); void sub_140845270(E &o); };
extern "C" void sub_140298d40(E *, i64, i64, E *, void *);
extern "C" void sub_140298f40(E *first, E *last, void *pred)
{
    if (last - first >= 2) {
        i64 n;
        do {
            --last;
            E val(*last);
            last->sub_140845270(*first);
            n = last - first;
            sub_140298d40(first, 0, n, &val, pred);
        } while (n > 1);
    }
}
