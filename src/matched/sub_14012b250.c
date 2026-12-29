#include <map>
struct Val { void *a; };
extern "C" bool sub_14013d0a0(void *, Val *);
extern "C" bool sub_14012b250(void *self, std::map<int, Val> &m)
{
    bool r = true;
    for (auto it = m.begin(); r && it != m.end(); ++it)
        r = sub_14013d0a0(self, &it->second);
    return r;
}
