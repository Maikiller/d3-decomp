#include <string>
struct S { char pad[0x10]; std::string s; int x; };
void f(S* p) { p->s.clear(); p->x = 0; }
