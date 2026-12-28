void F(int,void*,void*,void*,void*);
void f(char*p){F(*(int*)(p+0x68),p+0x150,p+0x154,p+0x15c,p+0x160); *(int*)(p+0x158)=1; *(int*)(p+0x164)=1; *(long long*)(p+0x168)=1;}
