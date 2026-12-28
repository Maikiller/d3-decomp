extern "C" void sub_140a737c0(void*);
struct N_140a61cc0 { char x; __forceinline ~N_140a61cc0(){ sub_140a737c0(this); } };
struct A_140a61cc0 { N_140a61cc0 n; ~A_140a61cc0(); };
A_140a61cc0::~A_140a61cc0(){}
