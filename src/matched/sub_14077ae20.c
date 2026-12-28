struct R{ void sub_14077adf0(int); };
struct S{ static R* sub_14077d270(); };
__forceinline R* g(){ return S::sub_14077d270(); }
void sub_14077ae20(void*p,int x){ g()->sub_14077adf0(x); }
