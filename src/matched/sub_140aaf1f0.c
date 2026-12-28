#include <string.h>
struct S { __int64 a; bool b; S() { memset(this, 0, sizeof *this); } S(__int64 x) : a(x), b(true) {} };
struct C { char pad[0xd0]; __int64 v; bool h; S get(); };
S C::get() { return h ? S(v) : S(); }
