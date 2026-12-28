typedef void(*F)(void*,void*);
void*sub_1404a01a0(void);
void sub_1405731a0(char*a){ void*o=*(void**)(a+0x68); F f=**(F**)o; f(o,sub_1404a01a0()); }
