// flags: /O2 /TP /GS- /EHa
struct A{A(); ~A(); char p[8];}; extern "C" void g(void*); 
struct B{ B(); ~B(); }; struct sub_1405e1100: A{ sub_1405e1100(); }; extern "C" void c1(void*); extern "C" void c2(void*);
struct X{ X(){c2(this);} }; struct Y: A { Y(); }; 
struct P{ P(); ~P(); }; struct Q{ Q(); ~Q(); }; struct F2: P { F2(); }; sub_1405e1100::sub_1405e1100(){ g(this); }
