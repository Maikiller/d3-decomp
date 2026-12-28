void G(char*,int,void*);
void f(char*p,int b){if(!b)G(p,b,*(void**)(p+0xd8));else G(p,b,0);}
