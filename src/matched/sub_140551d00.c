struct R{ void sub_140551c50(int); };
struct S{ static R* sub_1405003a0(); };
__forceinline R* g(){ return S::sub_1405003a0(); }
void sub_140551d00(void*p,int x){ g()->sub_140551c50(x); }
