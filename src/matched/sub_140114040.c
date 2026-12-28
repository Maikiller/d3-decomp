void g(void*,unsigned long long,const char*,char*);
void*f(void*p,const char*fmt,...){char*ap=(char*)&fmt+8; g(p,0x400,fmt,ap); return p;}
