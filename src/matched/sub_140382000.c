struct I{virtual void a();virtual void b();virtual void c();}; void f(void*x,I*p){if(p)p->c();} /* sub_140382000 */
