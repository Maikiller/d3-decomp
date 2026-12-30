struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
extern char g_1410b49a0[];
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_1408ada20 { char b[0x28]; void sub_1408ada20_m(); };
struct sub_1408aa960 {
  char b[0x28];
  sub_1408aa960();
  void *operator new(u64) { return sub_140175460(0x28); }
  void operator delete(void *);
  void sub_1408ada20(const sub_1408aa960 &);
};
extern "C" char *g_14178f840;
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(sub_1408aa960**)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
inline void set32(char* s, int bit, int off, unsigned v) { U(s,0x10) |= bit; U(s,off) = v; }
inline void set64(char* s, int bit, int off, u64 v) { U(s,0x10) |= bit; Q(s,off) = v; }
inline sub_1408aa960 *mut(char *s) { U(s,0x10) |= 1; if (!P(s,0x18)) P(s,0x18) = new sub_1408aa960; return P(s,0x18); }
inline const sub_1408aa960 &get(char *s) { return P(s,0x18) ? *P(s,0x18) : *P(g_14178f840,0x18); }
void sub_1407ab9a0(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_1410b49a0,0x574c).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) { sub_1408aa960 *d = mut(self); d->sub_1408ada20(get(from)); }
  if (hasbit(from,1)) set64(self, 2, 0x20, Q(from,0x20));
  if (hasbit(from,2)) set32(self, 4, 0x28, U(from,0x28));
 }
 sub_140af7270(self+0x8, from+0x8);
}
