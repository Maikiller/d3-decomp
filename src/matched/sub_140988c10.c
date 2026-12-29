struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
extern char g_1411337d0[];
extern "C" char *g_141808ef8;
struct sub_140934b60 {
  char d[0x28];
  sub_140934b60();
  void sub_14093d510(const sub_140934b60 &);
  void *operator new(u64 n) { return sub_140175460(n); }
  void operator delete(void *);
};
inline sub_140934b60 *mut1(char *s, int bit, int off) {
  U(s,0x10) |= bit;
  sub_140934b60 *p = *(sub_140934b60 **)(s+off);
  if (!p) { p = new sub_140934b60; *(sub_140934b60 **)(s+off) = p; }
  return p;
}
inline void merge1(sub_140934b60 *m, const char *s, int off) {
  sub_140934b60 *p = *(sub_140934b60 **)(s+off);
  m->sub_14093d510(p ? *p : **(sub_140934b60 **)(g_141808ef8 + off));
}
void sub_140988c10(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_1411337d0,0xe31).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) merge1(mut1(self, 1, 0x18), from, 0x18);
  if (hasbit(from,1)) { bool v = *(bool*)(from+0x20); U(self,0x10) |= 2; *(bool*)(self+0x20) = v; }
 }
 sub_140af7270(self+0x8, from+0x8);
}
