struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define Q(p,o) (*(unsigned __int64*)((char*)(p)+(o)))
#define B(p,o) (*(unsigned char*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
extern char g_141128d00[];
inline void set_a(char *s, bool v) { U(s,0x10) |= 0x1; B(s,0x20) = v; }
inline void set_b(char *s, unsigned __int64 v) { U(s,0x10) |= 0x2; Q(s,0x18) = v; }
extern "C" void sub_140940620(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_141128d00,0x3db4).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) set_a(self, *(bool*)(from+0x20));
  if (hasbit(from,1)) set_b(self, Q(from,0x18));
 }
 sub_140af7270(self+0x8, from+0x8);
}
