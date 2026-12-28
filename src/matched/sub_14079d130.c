struct sub_1402ae450{ char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450{ sub_140ad10f0(int, const char*, int); sub_140ad10f0& sub_140ad1360(const char*); };
struct LogFinisher{ void sub_140ad1230(sub_140ad10f0&); };
extern "C" void sub_140af7270(void*, const void*);
extern char g_1410b49a0[];
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
#define Q(p,o) (*(unsigned __int64*)((char*)(p)+(o)))
inline void set32(char* s, int bit, int off, unsigned v) { U(s,0x10) |= bit; U(s,off) = v; }
inline void set64(char* s, int bit, int off, unsigned __int64 v) { U(s,0x10) |= bit; Q(s,off) = v; }
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
extern "C" char* g_14178f778;
extern "C" void* sub_140175460(unsigned __int64);
extern "C" void sub_140175470(void*, unsigned __int64);
struct sub_1408aa960 { char c[0x28]; sub_1408aa960(); void* operator new(unsigned __int64 n){ return sub_140175460(n); } void operator delete(void* p, unsigned __int64 n){ sub_140175470(p,n); } void sub_1408ada20(const sub_1408aa960&); };
inline const sub_1408aa960& sub_of(const char* m) { sub_1408aa960* p = *(sub_1408aa960* const*)(m+0x18); return p ? *p : **(sub_1408aa960**)(g_14178f778+0x18); }
inline sub_1408aa960* mut(char* m) { U(m,0x10) |= 1; sub_1408aa960*& p = *(sub_1408aa960**)(m+0x18); if (!p) p = new sub_1408aa960; return p; }
void sub_14079d130(char* self, char* from){
 !(from!=self) ? LogFinisher().sub_140ad1230(sub_140ad10f0(3,g_1410b49a0,0x49c8).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
 if (U(from,0x10) & 0xff) {
  if (hasbit(from,0)) { sub_1408aa960* m = mut(self); m->sub_1408ada20(sub_of(from)); }
  if (hasbit(from,1)) set64(self, 2, 0x20, Q(from,0x20));
 }
 sub_140af7270(self+0x8, from+0x8);
}
