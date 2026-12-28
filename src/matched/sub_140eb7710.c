#include <intrin.h>
typedef void (*FN)(void*,void*);
#pragma code_seg(".aux")
struct B { char *p; __forceinline ~B() noexcept(false) { char*h=p-0x18; if(_InterlockedDecrement((long*)(h+0x10))<=0){void*m=*(void**)h; (*(FN*)(*(char**)m+8))(m,h);} } };
struct S : B { ~S() noexcept(false); };
#pragma code_seg()
S::~S() noexcept(false) {}
