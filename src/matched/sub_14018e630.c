extern unsigned*G; void g(void);
void f(int c){if(G){*G|=2; if(c){*G|=4; g();} else {*G&=~4; g();}}}
