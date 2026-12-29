struct Elem { char d[0x50]; };
struct Pred {};
extern "C" Elem *sub_140bb75c0(Elem *, Elem *, Elem *, Pred);

extern "C" Elem *sub_140bb7a50(Elem *first, Elem *last, Pred pred)
{
    Elem *mid = first + (last - first) / 2;
    --last;
    __int64 step = (last - first + 1) / 8;
    __int64 two = 2 * step;
    Elem *a = sub_140bb75c0(first, first + step, first + two, pred);
    Elem *b = sub_140bb75c0(mid - step, mid, mid + step, pred);
    Elem *c = sub_140bb75c0(last - two, last - step, last, pred);
    return sub_140bb75c0(a, b, c, pred);
}
