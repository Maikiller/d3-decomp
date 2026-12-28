struct E{int*p;void*q;}; struct P{const int&v; __forceinline bool operator()(const E&e)const{return *e.p==v;}};
extern "C" E* sub_140b591c0(E*a,E*b,P pred){ for(;a!=b;++a) if(pred(*a)) break; return a; }
