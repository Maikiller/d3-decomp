struct R{ void sub_140558650(int); };
struct S{ static R* sub_1405003a0(); };
__forceinline R* g(){ return S::sub_1405003a0(); }
void sub_14055b5e0(void*p,int x){ g()->sub_140558650(x); }
