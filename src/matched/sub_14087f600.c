extern void g(void*,char*);
void f(void*a,char*o){ if(*(int*)(o+0xe0)!=-1) *(int*)(o+0xe0)=-1; g(a,o); }
