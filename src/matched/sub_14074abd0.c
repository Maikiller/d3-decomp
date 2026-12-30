struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
extern "C" void *sub_140175460(unsigned __int64);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define Q(p,o) (*(unsigned __int64*)((char*)(p)+(o)))
#define B(p,o) (*(unsigned char*)((char*)(p)+(o)))
#define CHECK_NE(a,b,file,line,msg) (!((a)!=(b)) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,file,line).sub_140ad1360(msg)) : (void)0)
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
extern char g_14109cbd0[];
inline void set_f0(char *s, int v) { U(s,0x10) |= 0x1; *(int*)(s+0x20) = v; }
inline void set_f1(char *s, unsigned __int64 v) { U(s,0x10) |= 0x2; *(unsigned __int64*)(s+0x18) = v; }
inline void set_f2(char *s, int v) { U(s,0x10) |= 0x4; *(int*)(s+0x24) = v; }
inline void set_f3(char *s, int v) { U(s,0x10) |= 0x8; *(int*)(s+0x28) = v; }
extern "C" void sub_14074abd0(char* self, char* from){
 CHECK_NE(from, self, g_14109cbd0, 0x167a, "CHECK failed: (&from) != (this): ");
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) set_f0(self, *(int*)(from+0x20));
  if (hasbit(from,1)) set_f1(self, *(unsigned __int64*)(from+0x18));
  if (hasbit(from,2)) set_f2(self, *(int*)(from+0x24));
  if (hasbit(from,3)) set_f3(self, *(int*)(from+0x28));
 }
 sub_140af7270(self+0x8, from+0x8);
}
