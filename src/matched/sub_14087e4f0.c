extern "C" void sub_14017db00(void*); extern "C" void sub_14017de10(void*, void*, int);
extern "C" void* g_141403740;
struct R { R(){ sub_14017db00(this); } R(const R&); ~R(); char c[0x18]; };
R sub_14087e4f0(void* unused, int n){ R r; sub_14017de10(&r, g_141403740, n); return r; }
