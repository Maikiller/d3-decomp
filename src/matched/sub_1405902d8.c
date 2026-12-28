struct A{virtual void b(); constexpr A(){}}; struct B{virtual void b(); constexpr B(){}}; struct C:A,B{void b() override; constexpr C(){}}; C obj_1405902d8;
