struct O{virtual void a(); virtual void b(); virtual void c();};
struct D{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual int m(int,int,O**);};
int F(int);
void f(char*s,unsigned i,D*d,int fmt){if(i<*(unsigned*)(s+0x68)){O*o; if(!d->m(F(fmt),0,&o) && o) o->c();}}
