struct sub_1401eaf60{ void* vt; sub_1401eaf60(); ~sub_1401eaf60(); };
extern char g_14105bef0[];
struct A{ void* p; }; 
void sub_1401f0560(void*, A*, A*, void*, void*);
void sub_1404ff7a0(void*, void*, A*, A*);
struct sub_1404fe6d0 : sub_1401eaf60 { sub_1404fe6d0(void* x, void* y); };
sub_1404fe6d0::sub_1404fe6d0(void* x, void* y){ vt=g_14105bef0; A a; A b; sub_1401f0560(this,&a,&b,y,x); sub_1404ff7a0(this,x,&a,&b); }
