struct R{ void sub_140546640(int); };
struct S{ static R* sub_1405003a0(); };
__forceinline R* g(){ return S::sub_1405003a0(); }
void sub_1402ee1e0(void*p,int x){ g()->sub_140546640(x); }
