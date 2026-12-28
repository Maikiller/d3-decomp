struct M_140b77ff0 { char x; ~M_140b77ff0(); };
struct N_140b7a300 { M_140b77ff0 m; __forceinline ~N_140b7a300(){} };
struct A_140b7a300 { N_140b7a300 n; ~A_140b7a300(); };
A_140b7a300::~A_140b7a300(){}
