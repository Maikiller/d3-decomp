extern "C" void *sub_140175460(unsigned __int64);
void sub_140175be0(void *);
inline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
inline void operator delete(void *p) { sub_140175be0(p); }
struct sub_140ae37a0 { sub_140ae37a0(); char d[0xc8]; };
extern "C" sub_140ae37a0 *g_14180af98;
void sub_140aecf40(void);
extern "C" void sub_140ad16a0(void (*)(void));
void sub_140aee0f0(void) { g_14180af98 = new sub_140ae37a0; sub_140ad16a0(sub_140aecf40); }
