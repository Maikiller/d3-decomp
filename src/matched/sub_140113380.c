__declspec(dllimport) int F(void); void g(int); void f(int k){if(k!=3&&k) return; g(F());}
