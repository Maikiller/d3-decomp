extern "C" void sub_140af9460(int,void*,void*); extern "C" void sub_140af92f0(int,void*,void*); extern "C" void sub_140b04570(void*,void*);
extern "C" char* g_141809158;
static inline bool has(const char* p, int b){ return (*(const unsigned*)(p+0x10) >> b) & 1; }
void sub_140999ca0(char* p, void* out){
  if (has(p,0)) { void* m = *(void**)(p+0x18); if (!m) m = *(void**)(g_141809158+0x18); sub_140af9460(1,m,out); }
  if (has(p,1)) sub_140af92f0(3,*(void**)(p+0x20),out);
  char* u = *(char**)(p+8);
  if (u && *(__int64*)(u+8)) sub_140b04570(p+8,out);
}
