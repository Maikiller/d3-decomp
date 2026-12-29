typedef __int64 *Iterator;
struct Predicate { void *compare; };
extern "C" Iterator sub_140bafae0(Iterator, Iterator, Iterator, void *);

static __forceinline Iterator sample(Iterator first, Iterator mid, Iterator last, Predicate pred) {
    void *cmp = pred.compare;
    __int64 step = (last - first + 1) / 8;
    Iterator a = sub_140bafae0(first, first + step, first + 2 * step, cmp);
    Iterator b = sub_140bafae0(mid - step, mid, mid + step, cmp);
    Iterator c = sub_140bafae0(last - 2 * step, last - step, last, cmp);
    return sub_140bafae0(a, b, c, cmp);
}

extern "C" Iterator sub_140bafc60(Iterator first, Iterator end, Predicate pred) {
    Iterator mid = first + (end - first) / 2;
    return sample(first, mid, --end, pred);
}
