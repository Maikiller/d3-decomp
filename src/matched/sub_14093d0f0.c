struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
extern char g_141128d00[];
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define B(p,o) (*(unsigned char*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
inline void set8(char* s, int bit, int off, unsigned char v) { U(s,0x10) |= bit; B(s,off) = v; }
void sub_14093d0f0(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_141128d00,0x13d2).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) set8(self, 1, 0x18, B(from,0x18));
  if (hasbit(from,1)) set8(self, 2, 0x19, B(from,0x19));
  if (hasbit(from,2)) set8(self, 4, 0x1a, B(from,0x1a));
  if (hasbit(from,3)) set8(self, 8, 0x1b, B(from,0x1b));
  if (hasbit(from,4)) set8(self, 0x10, 0x1c, B(from,0x1c));
 }
 sub_140af7270(self+0x8, from+0x8);
}
