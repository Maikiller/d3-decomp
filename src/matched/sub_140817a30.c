struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
extern char g_1410c12b0[];
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Str {
  char *data; u64 len; u64 cap; char buf[0x10];
  void sub_14017b950(const char *, u64);
  Str() { len = 0; data = buf; cap = (cap & 0x800000000000000f) | 0xf; cap |= 0x8000000000000000; data[0] = 0; }
  void *operator new(u64) { return sub_140175460(0x28); }
  void operator delete(void *);
};
extern "C" Str *g_14180aec8;
inline void set_str(char *s, const Str &v) {
  U(s,0x10) |= 0x1;
  Str *p = *(Str **)(s+0x18);
  if (p == g_14180aec8) {
    p = new Str;
    *(Str **)(s+0x18) = p;
  }
  if (p != &v) p->sub_14017b950(v.data, v.len);
}
inline void set_x(char *self, unsigned v) { U(self,0x10) |= 0x2; U(self,0x20) = v; }
void sub_140817a30(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_1410c12b0,0x4032).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) set_str(self, **(Str **)(from+0x18));
  if (hasbit(from,1)) set_x(self, U(from,0x20));
 }
 sub_140af7270(self+0x8, from+0x8);
}
