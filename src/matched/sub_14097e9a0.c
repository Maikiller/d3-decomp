struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char v4(); };
extern "C" char* g_141808dc8;
static inline bool has(const char* p, int b){ return (*(const unsigned*)(p+0x10) >> b) & 1; }
bool sub_14097e9a0(char* p){
  if (has(p,1)) { M* m = *(M**)(p+0x20); if (!m) m = *(M**)(g_141808dc8+0x20); return m->v4() != 0; }
  return true;
}
