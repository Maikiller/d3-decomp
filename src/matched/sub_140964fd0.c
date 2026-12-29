struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
extern char g_14112dc20[];
extern "C" char *g_1418088e0;
struct sub_14092f3e0 {
  char d[0x28];
  sub_14092f3e0();
  void sub_14092f9b0(const sub_14092f3e0 &);
  void *operator new(u64 n) { return sub_140175460(n); }
  void operator delete(void *);
};
struct sub_14092f390 {
  char d[0x28];
  sub_14092f390();
  void sub_14092f7d0(const sub_14092f390 &);
  void *operator new(u64 n) { return sub_140175460(n); }
  void operator delete(void *);
};
inline sub_14092f3e0 *mut1(char *s, int bit, int off) {
  U(s,0x10) |= bit;
  sub_14092f3e0 *p = *(sub_14092f3e0 **)(s+off);
  if (!p) { p = new sub_14092f3e0; *(sub_14092f3e0 **)(s+off) = p; }
  return p;
}
inline void merge1(sub_14092f3e0 *m, const char *s, int off) {
  sub_14092f3e0 *p = *(sub_14092f3e0 **)(s+off);
  m->sub_14092f9b0(p ? *p : **(sub_14092f3e0 **)(g_1418088e0 + off));
}
inline sub_14092f390 *mut2(char *s, int bit, int off) {
  U(s,0x10) |= bit;
  sub_14092f390 *p = *(sub_14092f390 **)(s+off);
  if (!p) { p = new sub_14092f390; *(sub_14092f390 **)(s+off) = p; }
  return p;
}
inline void merge2(sub_14092f390 *m, const char *s, int off) {
  sub_14092f390 *p = *(sub_14092f390 **)(s+off);
  m->sub_14092f7d0(p ? *p : **(sub_14092f390 **)(g_1418088e0 + off));
}
void sub_140964fd0(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_14112dc20,0x508).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) merge1(mut1(self, 1, 0x18), from, 0x18);
  if (hasbit(from,1)) merge2(mut2(self, 2, 0x20), from, 0x20);
  if (hasbit(from,2)) { u64 v = *(u64*)(from+0x28); U(self,0x10) |= 4; *(u64*)(self+0x28) = v; }
 }
 sub_140af7270(self+0x8, from+0x8);
}
