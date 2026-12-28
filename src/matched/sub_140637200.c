extern "C" void sub_14064b380(void*,void*);
struct N_140637200 { void* p; __forceinline ~N_140637200(){ sub_14064b380(this,p); } };
struct A_140637200 { N_140637200 n; ~A_140637200(); };
A_140637200::~A_140637200(){}
