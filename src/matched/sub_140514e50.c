struct sub_1401eaf60{ void* vt; sub_1401eaf60(); ~sub_1401eaf60(); };
extern char g_14105de60[];
struct A{ void* p; };
void sub_1401f0560(void*, A*, A*, void*, void*);
void sub_140515270(void*, void*, A*, A*);
struct sub_140514e50 : sub_1401eaf60 { sub_140514e50(void* x, void* y); };
sub_140514e50::sub_140514e50(void* x, void* y){ vt=g_14105de60; A a; A b; sub_1401f0560(this,&a,&b,y,x); sub_140515270(this,x,&a,&b); }
