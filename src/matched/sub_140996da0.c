struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
extern char g_141135b30[];
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_14092f7d0 { char b[0x28]; void sub_14092f7d0_m(); };
struct sub_14092f390 {
  char b[0x28];
  sub_14092f390();
  void *operator new(u64) { return sub_140175460(0x28); }
  void operator delete(void *);
  void sub_14092f7d0(const sub_14092f390 &);
};
extern "C" char *g_1418091c8;
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(sub_14092f390**)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
inline void set32(char* s, int bit, int off, unsigned v) { U(s,0x10) |= bit; U(s,off) = v; }
inline void set64(char* s, int bit, int off, u64 v) { U(s,0x10) |= bit; Q(s,off) = v; }
inline sub_14092f390 *mut(char *s) { U(s,0x10) |= 1; if (!P(s,0x18)) P(s,0x18) = new sub_14092f390; return P(s,0x18); }
inline const sub_14092f390 &get(char *s) { return P(s,0x18) ? *P(s,0x18) : *P(g_1418091c8,0x18); }
void sub_140996da0(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_141135b30,0x182e).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) { sub_14092f390 *d = mut(self); d->sub_14092f7d0(get(from)); }
  if (hasbit(from,1)) set64(self, 2, 0x20, Q(from,0x20));
  if (hasbit(from,2)) set32(self, 4, 0x28, U(from,0x28));
 }
 sub_140af7270(self+0x8, from+0x8);
}
