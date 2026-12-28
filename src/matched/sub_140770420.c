void* sub_1406fe1c0(void*, int, int); void sub_1406ff870(void*, void**);
extern void* g_1417aa4e0; int sub_140770400(void*);
struct R{ void* p; R(){} ~R(){ void* t=p; sub_1406ff870(g_1417aa4e0,&t); } };
int sub_140770420(int a){ R r; void* h=sub_1406fe1c0(g_1417aa4e0,a,0); r.p=h; return sub_140770400(h); }
