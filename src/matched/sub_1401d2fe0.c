typedef __int64 *Iterator;
struct Predicate { void *compare; };
extern "C" Iterator sub_1401929f0(Iterator, Iterator, Iterator, void *);

static __forceinline Iterator sample(Iterator first, Iterator mid, Iterator last, Predicate pred) {
    void *cmp = pred.compare;
    __int64 step = (last - first + 1) / 8;
    Iterator a = sub_1401929f0(first, first + step, first + 2 * step, cmp);
    Iterator b = sub_1401929f0(mid - step, mid, mid + step, cmp);
    Iterator c = sub_1401929f0(last - 2 * step, last - step, last, cmp);
    return sub_1401929f0(a, b, c, cmp);
}

extern "C" Iterator sub_1401d2fe0(Iterator first, Iterator end, Predicate pred) {
    Iterator mid = first + (end - first) / 2;
    return sample(first, mid, --end, pred);
}
