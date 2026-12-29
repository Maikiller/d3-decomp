#include <string>
#include <new>
extern "C" void sub_1401631a0(std::string *, std::string *, void *);
struct Guard {
    std::string *first;
    std::string *last;
    void *al;
    ~Guard() { sub_1401631a0(first, last, al); }
};
extern "C" std::string *sub_140164c10(std::string *first, std::string *end, std::string *dest, void *al)
{
    Guard g = { dest, dest, al };
    for (; first != end; ++first) {
        ::new ((void *)g.last) std::string(static_cast<std::string &&>(*first));
        ++g.last;
    }
    g.first = g.last;
    return g.last;
}
