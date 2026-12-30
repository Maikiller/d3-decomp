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
extern char g_1410db5d0[];
inline void set_f0(char *s, int v) { U(s,0x10) |= 0x1; *(int*)(s+0x18) = v; }
inline void set_f1(char *s, int v) { U(s,0x10) |= 0x2; *(int*)(s+0x1c) = v; }
extern "C" char *g_1417e9478;
struct sub_14086be50 { char d[64]; sub_14086be50(); void sub_14086f7e0(const sub_14086be50 &); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
inline sub_14086be50 *mut_f2(char *s) { U(s,0x10) |= 0x4; sub_14086be50 *p = *(sub_14086be50 **)(s+0x20); if (!p) { p = new sub_14086be50; *(sub_14086be50 **)(s+0x20) = p; } return p; }
inline const sub_14086be50 &get_f2(const char *s) { const sub_14086be50 *p = *(sub_14086be50 *const *)(s+0x20); return p ? *p : **(sub_14086be50 *const *)(g_1417e9478+0x20); }
extern "C" void sub_1408a93b0(char* self, char* from){
 CHECK_NE(from, self, g_1410db5d0, 0x34e, "CHECK failed: (&from) != (this): ");
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) set_f0(self, *(int*)(from+0x18));
  if (hasbit(from,1)) set_f1(self, *(int*)(from+0x1c));
  if (hasbit(from,2)) { sub_14086be50 *m = mut_f2(self); m->sub_14086f7e0(get_f2(from)); }
 }
 sub_140af7270(self+0x8, from+0x8);
}
