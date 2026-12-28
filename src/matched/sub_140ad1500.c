extern "C" void* sub_140175460(int); extern "C" void sub_140ad13f0(); extern "C" void sub_140ad16a0(void(*)());
struct sub_140ad1130 { sub_140ad1130(); void* operator new(unsigned __int64){ return sub_140175460(8); } void operator delete(void*); char c[8]; };
extern "C" sub_140ad1130* g_14180af18;
void sub_140ad1500(){ g_14180af18 = new sub_140ad1130; sub_140ad16a0(sub_140ad13f0); }
