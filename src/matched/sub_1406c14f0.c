void* operator new(unsigned __int64);
struct X { X(void*); char d[0x80]; };
struct O { char p[0xe8]; char f; };
X* sub_1406c14f0(O* o){ if(!o->f) return 0; return new X(o); }
