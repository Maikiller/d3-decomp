void operator delete(void*, unsigned __int64);
void Fr(void*);
struct __declspec(code_seg(".x")) B{ virtual ~B(); char p[0x18]; };
struct S:B{ void*q; __declspec(code_seg(".x")) S(); __declspec(code_seg(".x")) virtual ~S(); };
__forceinline S::~S(){ Fr(q); q=0; }
S::S(){}
