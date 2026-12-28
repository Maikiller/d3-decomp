extern "C" char sub_14071e310(void*);
struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char v4(); };
extern "C" char* g_14180b040;
static inline bool has(const char* p, int b){ return (*(const unsigned*)(p+0x10) >> b) & 1; }
bool sub_140b0bcd0(char* p){
  if (sub_14071e310(p+0x20)) {
  if (has(p,2)) { M* m = *(M**)(p+0x38); if (!m) m = *(M**)(g_14180b040+0x38); return m->v4() != 0; }
  return true; }
  return false;
}
