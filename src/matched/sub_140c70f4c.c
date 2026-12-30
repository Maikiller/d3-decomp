#include <intrin.h>
extern "C" int sub_140c71ec8(void);
extern "C" void *volatile g_14181dcc0;
bool sub_140c70f4c(void) {
    if (sub_140c71ec8()) {
        void *const fiber = *(void **)(__readgsqword(0x30) + 8);
        void *current;
        while ((current = _InterlockedCompareExchangePointer(&g_14181dcc0, fiber, 0)) != 0) {
            if (fiber == current) return true;
        }
    }
    return false;
}
