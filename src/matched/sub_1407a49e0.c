struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
extern char g_1410b49a0[];
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define Q(p,o) (*(unsigned __int64*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
inline void set32(char* s, int bit, int off, unsigned v) { U(s,0x10) |= bit; U(s,off) = v; }
inline void set64(char* s, int bit, int off, unsigned __int64 v) { U(s,0x10) |= bit; Q(s,off) = v; }
void sub_1407a49e0(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_1410b49a0,0x993e).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) set64(self, 1, 0x18, Q(from,0x18));
  if (hasbit(from,1)) set32(self, 2, 0x20, U(from,0x20));
  if (hasbit(from,2)) set32(self, 4, 0x24, U(from,0x24));
  if (hasbit(from,3)) set64(self, 8, 0x28, Q(from,0x28));
 }
 sub_140af7270(self+0x8, from+0x8);
}
