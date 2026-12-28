struct M_140ed1e50 { char x; ~M_140ed1e50(); };
struct N_140ed2480 { M_140ed1e50 m; __forceinline ~N_140ed2480(){} };
struct A_140ed2480 { N_140ed2480 n; ~A_140ed2480(); };
A_140ed2480::~A_140ed2480(){}
