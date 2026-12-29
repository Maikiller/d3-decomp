struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
extern char g_1410b49a0[];
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define Q(p,o) (*(unsigned __int64*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_1408aa910 {
  char d[0x28];
  sub_1408aa910();
  void sub_1408ad840(const sub_1408aa910 &);
  void *operator new(u64 n) { return sub_140175460(n); }
  void operator delete(void *);
};
typedef sub_1408aa910 Msg;
extern "C" char *g_14178f5c0;
inline Msg *mut(char *s, int bit, int off) {
  U(s,0x10) |= bit;
  Msg *p = *(Msg **)(s+off);
  if (!p) { p = new Msg; *(Msg **)(s+off) = p; }
  return p;
}
inline const Msg &get(const char *s, int off) {
  Msg *p = *(Msg **)(s+off);
  return p ? *p : **(Msg **)(g_14178f5c0 + off);
}
inline void merge(Msg *m, const char *s, int off) { m->sub_1408ad840(get(s, off)); }
void sub_1407a7d00(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_1410b49a0,0x28cd).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) merge(mut(self, 1, 0x18), from, 0x18);
  if (hasbit(from,1)) merge(mut(self, 2, 0x20), from, 0x20);
 }
 sub_140af7270(self+0x8, from+0x8);
}
