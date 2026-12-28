struct R{ void sub_14077ada0(int); };
struct S{ static R* sub_14077d270(); };
__forceinline R* g(){ return S::sub_14077d270(); }
void sub_14077add0(void*p,int x){ g()->sub_14077ada0(x); }
