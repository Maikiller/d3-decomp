struct R{ void sub_1405c3530(int); };
struct S{ static R* sub_1405003a0(); };
__forceinline R* g(){ return S::sub_1405003a0(); }
void sub_1405c3980(void*p,int x){ g()->sub_1405c3530(x); }
