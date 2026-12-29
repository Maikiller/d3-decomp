extern "C" bool sub_14031f720(void *, void *);
struct Pred { void *key; bool operator()(void *v) const { return sub_14031f720(key, v); } };
extern "C" void **sub_14083fe20(void **first, void **last, Pred pred) {
    for (; first != last; ++first)
        if (pred(*first)) break;
    return first;
}
