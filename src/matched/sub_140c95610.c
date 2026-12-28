struct S{ virtual void a(); virtual int f(void**); char p[0x54]; unsigned short lo:13,b:1,hi:2; char q[0x162]; void*x; bool g()const{return b;} };
extern "C" int sub_140c95610(S*s,void**o){ if(s->g()){ *o=s->x; return 0;} return s->f(o); }
