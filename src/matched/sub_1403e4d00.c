struct R{ void sub_1403e1a10(int); };
struct S{ static R* sub_1405003a0(); };
__forceinline R* g(){ return S::sub_1405003a0(); }
void sub_1403e4d00(void*p,int x){ g()->sub_1403e1a10(x); }
