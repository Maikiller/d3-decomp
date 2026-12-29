#include <vector>
struct Obj { void sub_1406b6710(void *); };
struct F { Obj *o; F() {} void operator()(void *x) { o->sub_1406b6710(x); } };
F sub_1406abce0(std::vector<void*>::const_iterator first, std::vector<void*>::const_iterator last, F fn)
{
    for (; first != last; ++first)
        fn(*first);
    return fn;
}
