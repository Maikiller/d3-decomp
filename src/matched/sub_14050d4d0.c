struct sub_1401eaf60{ void* vt; sub_1401eaf60(); ~sub_1401eaf60(); };
extern char g_14105ca88[];
struct A{ void* p; };
void sub_1401f0560(void*, A*, A*, void*, void*);
void sub_14050dd30(void*, void*, A*, A*);
struct sub_14050d4d0 : sub_1401eaf60 { sub_14050d4d0(void* x, void* y); };
sub_14050d4d0::sub_14050d4d0(void* x, void* y){ vt=g_14105ca88; A a; A b; sub_1401f0560(this,&a,&b,y,x); sub_14050dd30(this,x,&a,&b); }
