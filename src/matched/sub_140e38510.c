#include <xmemory>
struct T { char d[0x18]; };
extern "C" void sub_140e38510(void *self, T *p, unsigned __int64 n)
{
    std::_Deallocate<16>(p, sizeof(T) * n);
}
