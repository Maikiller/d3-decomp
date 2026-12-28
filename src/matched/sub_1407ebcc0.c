extern void g(void*,char*);
void f(void*a,char*o){ if(*(int*)(o+0x328)!=0 && *(int*)(o+0x45c)!=-1) *(int*)(o+0x45c)=-1; g(a,o); }
