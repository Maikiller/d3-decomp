/* adjustor thunk{24} de heranca multipla; ctor isolado em outra secao */
struct B0 { B0(); virtual void m(); __int64 x[2]; };
struct B1 { B1(); virtual void m(); };
struct sub_14016dd50 : B0, B1 { sub_14016dd50(); virtual void m(); };
#pragma code_seg("ctor")
sub_14016dd50::sub_14016dd50(){}
#pragma code_seg()
