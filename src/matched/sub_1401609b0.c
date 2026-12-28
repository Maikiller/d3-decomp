#include <xmemory>
struct T { char d[0x18]; };
extern "C" void sub_1401609b0(void *self, T *p, unsigned __int64 n)
{
    std::_Deallocate<16>(p, sizeof(T) * n);
}
