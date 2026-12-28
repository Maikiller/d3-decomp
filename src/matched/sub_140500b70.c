struct sub_1401eaf60{ void* vt; sub_1401eaf60(); ~sub_1401eaf60(); };
extern char g_14105c198[];
struct A{ void* p; };
void sub_1401f0560(void*, A*, A*, void*, void*);
void sub_1405013c0(void*, void*, A*, A*);
struct sub_140500b70 : sub_1401eaf60 { sub_140500b70(void* x, void* y); };
sub_140500b70::sub_140500b70(void* x, void* y){ vt=g_14105c198; A a; A b; sub_1401f0560(this,&a,&b,y,x); sub_1405013c0(this,x,&a,&b); }
