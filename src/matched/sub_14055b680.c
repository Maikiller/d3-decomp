struct R{ void sub_14055ae60(int); };
struct S{ static R* sub_1405003a0(); };
__forceinline R* g(){ return S::sub_1405003a0(); }
void sub_14055b680(void*p,int x){ g()->sub_14055ae60(x); }
