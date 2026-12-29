struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
extern char g_141214700[];
extern "C" char *g_1418721a0;
struct sub_1409348a0 {
  char d[0x40];
  sub_1409348a0();
  void sub_14093c260(const sub_1409348a0 &);
  void *operator new(u64 n) { return sub_140175460(n); }
  void operator delete(void *);
};
inline sub_1409348a0 *mut1(char *s, int bit, int off) {
  U(s,0x10) |= bit;
  sub_1409348a0 *p = *(sub_1409348a0 **)(s+off);
  if (!p) { p = new sub_1409348a0; *(sub_1409348a0 **)(s+off) = p; }
  return p;
}
inline void merge1(sub_1409348a0 *m, const char *s, int off) {
  sub_1409348a0 *p = *(sub_1409348a0 **)(s+off);
  m->sub_14093c260(p ? *p : **(sub_1409348a0 **)(g_1418721a0 + off));
}
void sub_140f05680(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_141214700,0x4a4).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) merge1(mut1(self, 1, 0x18), from, 0x18);
  if (hasbit(from,1)) { bool v = *(bool*)(from+0x20); U(self,0x10) |= 2; *(bool*)(self+0x20) = v; }
 }
 sub_140af7270(self+0x8, from+0x8);
}
