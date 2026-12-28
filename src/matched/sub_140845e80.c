extern "C" char sub_14071e310(void*);
struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char v4(); };
extern "C" char* g_1417a8900;
static inline bool has(const char* p, int b){ return (*(const unsigned*)(p+0x10) >> b) & 1; }
bool sub_140845e80(char* p){
  if (sub_14071e310(p+0x18)) {
  if (has(p,9)) { M* m = *(M**)(p+0x50); if (!m) m = *(M**)(g_1417a8900+0x50); return m->v4() != 0; }
  return true; }
  return false;
}
