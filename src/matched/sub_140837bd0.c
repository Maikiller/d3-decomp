void* sub_1406fe1c0(void*, int, int); void sub_1406ff870(void*, void**);
extern void* g_1417657d0; int sub_140837b80(void*);
struct R{ void* p; R(){} ~R(){ void* t=p; sub_1406ff870(g_1417657d0,&t); } };
int sub_140837bd0(int a){ R r; void* h=sub_1406fe1c0(g_1417657d0,a,0); r.p=h; return sub_140837b80(h); }
