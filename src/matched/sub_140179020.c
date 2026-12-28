struct S { void* p; S(){} };
extern S sub_140178e10(void*);
extern void sub_140178ff0(void*,int);
extern "C" void sub_140179020(void* a,int b){ sub_140178ff0(sub_140178e10(a).p,b); }
