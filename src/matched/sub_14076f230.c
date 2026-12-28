void* sub_1406fe1c0(void*, int, int); void sub_1406ff870(void*, void**);
extern void* g_1417657d0; int sub_14072f3c0(void*, int);
struct R{ void* p; R(){} ~R(){ void* t=p; sub_1406ff870(g_1417657d0,&t); } };
inline void get(R& r,int b){ r.p=sub_1406fe1c0(g_1417657d0,b,0); }
int sub_14076f230(int a, int b){ R r; get(r,b); return sub_14072f3c0(*(void**)((char*)r.p+0x60),a); }
