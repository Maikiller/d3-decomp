struct A{virtual void b(); void* p; constexpr A():p(0){}}; struct B{virtual void b(); constexpr B(){}}; struct C:A,B{void b() override; constexpr C(){}}; C obj_1405902e4;
