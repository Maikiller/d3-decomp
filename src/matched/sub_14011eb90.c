void**g(void); void h(void*); void f(void*p){char*s=(char*)g(); if(*(void**)(s+8)!=p) h(*(void**)(s+8)); *(void**)(s+8)=p;}
