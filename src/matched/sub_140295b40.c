struct A_140175460 { static void* operator new(unsigned __int64); static void operator delete(void*); };
struct sub_140294ba0 : A_140175460 { char p[0x2df0]; sub_140294ba0(); };
extern "C" sub_140294ba0* g_14166ee90;
extern "C" void sub_140295b40() { g_14166ee90 = new sub_140294ba0; }
