struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char v4(); };
extern "C" char* g_1418091a8;
bool sub_140994df0(char* p){
  if (*(volatile unsigned*)(p+0x10) & 1) { M* m = *(M**)(p+0x18); if (!m) m = *(M**)(g_1418091a8+0x18); return m->v4() != 0; }
  return false;
}
