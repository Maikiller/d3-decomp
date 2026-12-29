#include <intrin.h>
struct Data;
struct Mgr { virtual void v0(); virtual void Free(Data *); };
struct Data { Mgr *mgr; int len; int alloc; long refs; int pad; };
struct SB { char *p; __forceinline ~SB() { Data *d = (Data *)(p - 0x18); if (_InterlockedDecrement(&d->refs) <= 0) d->mgr->Free(d); } };
struct S : SB { __forceinline ~S() {} };
struct B { virtual ~B() {} };
struct D : B { __int64 x8; S s; char rest[0x158 - 0x18]; virtual ~D(); };
D::~D() {}
