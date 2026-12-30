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
extern char g_1410b49a0[];
inline void set_f0(char *s, unsigned __int64 v) { U(s,0x10) |= 0x1; *(unsigned __int64*)(s+0x18) = v; }
inline void set_f1(char *s, bool v) { U(s,0x10) |= 0x2; *(bool*)(s+0x28) = v; }
extern "C" char *g_14178f4f8;
struct sub_1408aa770 { char d[40]; sub_1408aa770(); void sub_1408accd0(const sub_1408aa770 &); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
inline sub_1408aa770 *mut_f2(char *s) { U(s,0x10) |= 0x4; sub_1408aa770 *p = *(sub_1408aa770 **)(s+0x20); if (!p) { p = new sub_1408aa770; *(sub_1408aa770 **)(s+0x20) = p; } return p; }
inline const sub_1408aa770 &get_f2(const char *s) { const sub_1408aa770 *p = *(sub_1408aa770 *const *)(s+0x20); return p ? *p : **(sub_1408aa770 *const *)(g_14178f4f8+0x20); }
extern "C" void sub_14079e310(char* self, char* from){
 CHECK_NE(from, self, g_1410b49a0, 0x8357, "CHECK failed: (&from) != (this): ");
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) set_f0(self, *(unsigned __int64*)(from+0x18));
  if (hasbit(from,1)) set_f1(self, *(bool*)(from+0x28));
  if (hasbit(from,2)) { sub_1408aa770 *m = mut_f2(self); m->sub_1408accd0(get_f2(from)); }
 }
 sub_140af7270(self+0x8, from+0x8);
}
