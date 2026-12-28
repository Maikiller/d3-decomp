void G(char*);
extern char *g;
void f(char*p){if(*(int*)(p+0x1dc)==*(int*)(g+0x54))G(p);}
