struct M_140b33060 { char x; ~M_140b33060(); };
struct N_140b33930 { M_140b33060 m; __forceinline ~N_140b33930(){} };
struct A_140b33930 { N_140b33930 n; ~A_140b33930(); };
A_140b33930::~A_140b33930(){}
