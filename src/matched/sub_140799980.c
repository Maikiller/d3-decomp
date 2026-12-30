struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define Q(p,o) (*(unsigned __int64*)((char*)(p)+(o)))
#define B(p,o) (*(unsigned char*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
extern char g_1410b49a0[];
extern "C" void *sub_140175460(unsigned __int64);
extern "C" char *g_14178f850;
struct M1 { char d[0x28]; M1(); void sub_1408ada20(const M1 &); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
struct M2 { char d[0x40]; M2(); void sub_14088fa40(const M2 &); void *operator new(unsigned __int64 n) { return sub_140175460(n); } void operator delete(void *); };
typedef M1 C1; typedef M2 C2;
inline C1 *mut_a(char *s) { U(s,0x10) |= 0x1; if (!*(C1 **)(s+0x18)) *(C1 **)(s+0x18) = new C1; return *(C1 **)(s+0x18); }
inline C2 *mut_b(char *s) { U(s,0x10) |= 0x2; if (!*(C2 **)(s+0x20)) *(C2 **)(s+0x20) = new C2; return *(C2 **)(s+0x20); }
inline const M1 &get_a(const char *s) { const M1 *p = *(M1 *const *)(s+0x18); return p ? *p : **(M1 *const *)(g_14178f850+0x18); }
inline const M2 &get_b(const char *s) { const M2 *p = *(M2 *const *)(s+0x20); return p ? *p : **(M2 *const *)(g_14178f850+0x20); }
inline void set_c(char *s, int v) { U(s,0x10) |= 0x4; U(s,0x28) = v; }
extern "C" void sub_140799980(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_1410b49a0,0x5888).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) { C1 *m = mut_a(self); m->sub_1408ada20(get_a(from)); }
  if (hasbit(from,1)) { C2 *m = mut_b(self); m->sub_14088fa40(get_b(from)); }
  if (hasbit(from,2)) set_c(self, U(from,0x28));
 }
 sub_140af7270(self+0x8, from+0x8);
}
