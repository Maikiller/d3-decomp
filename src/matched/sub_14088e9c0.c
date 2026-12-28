extern "C" char sub_14071e310(void*);
struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char v4(); };
extern "C" char* g_1417c4088;
static inline bool has(const char* p, int b){ return (*(const unsigned*)(p+0x10) >> b) & 1; }
bool sub_14088e9c0(char* p){
  if (sub_14071e310(p+0x28)) {
  if (has(p,2)) { M* m = *(M**)(p+0x40); if (!m) m = *(M**)(g_1417c4088+0x40); return m->v4() != 0; }
  return true; }
  return false;
}
