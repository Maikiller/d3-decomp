extern "C" void sub_140915e20(void*,void*);
struct N_140910060 { void* p; __forceinline ~N_140910060(){ sub_140915e20(this,p); } };
struct A_140910060 { N_140910060 n; ~A_140910060(); };
A_140910060::~A_140910060(){}
