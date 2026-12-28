typedef unsigned __int64 size_t;
void mfree(void*, int, const char*, int, const char*);
struct M { ~M(); char p[8]; };
struct Str { union { char buf[16]; char* ptr; }; size_t size; size_t cap;
  ~Str(){ if (cap > 15) mfree(ptr, 0, "x", 0, "x"); size = 0; cap = 15; buf[0] = 0; } };
struct B { virtual ~B(){} };
struct D : B { M m; Str a; Str b; virtual ~D(); };
D::~D(){}
