extern "C" bool sub_1409029c0(void *, void *);
struct Pred { void *key; bool operator()(void *v) const { return sub_1409029c0(key, v); } };
extern "C" void **sub_1406b90b0(void **first, void **last, Pred pred) {
    for (; first != last; ++first)
        if (pred(*first)) break;
    return first;
}
