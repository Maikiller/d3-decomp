struct sub_14050ca80{ void* vt; sub_14050ca80(); ~sub_14050ca80(); };
extern char g_14105cbd8[];
struct A{ void* p; };
void sub_1401f0560(void*, A*, A*, void*, void*);
void sub_14050ecf0(void*, void*, A*, A*);
struct sub_14050e900 : sub_14050ca80 { sub_14050e900(void* x, void* y); };
sub_14050e900::sub_14050e900(void* x, void* y){ vt=g_14105cbd8; A a; A b; sub_1401f0560(this,&a,&b,y,x); sub_14050ecf0(this,x,&a,&b); }
