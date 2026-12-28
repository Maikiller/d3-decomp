struct R{ void sub_140545370(int); };
struct S{ static R* sub_1405003a0(); };
__forceinline R* g(){ return S::sub_1405003a0(); }
void sub_140545af0(void*p,int x){ g()->sub_140545370(x); }
