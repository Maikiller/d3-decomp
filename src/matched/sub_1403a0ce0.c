extern void *D[];
void a(void*); void b(void*); void c(void*);
struct S { void *vt; char p[0x190]; void *m0, *m1, *m2; ~S(); };
S::~S() { vt = D; a(m0); b(m1); c(m2); }
