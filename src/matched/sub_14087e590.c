extern "C" void sub_14017db00(void*); extern "C" void sub_14017de10(void*, void*, int);
extern "C" void* g_1414037a8;
struct R { R(){ sub_14017db00(this); } R(const R&); ~R(); char c[0x18]; };
R sub_14087e590(void* unused, int n){ R r; sub_14017de10(&r, g_1414037a8, n); return r; }
