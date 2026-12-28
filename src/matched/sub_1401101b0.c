typedef unsigned __int64 u64;
u64 strlen(const char*);
void* memcpy(void*,const void*,u64);
#pragma intrinsic(strlen,memcpy)
extern char* F(void*,const char*);
extern void M(void*,const void*,u64);
extern const char g1[];
__declspec(align(4)) extern const char g2[4];
void f(void* a){
  char* p=F(a,g1);
  if(p){ M(p+3,p+2,strlen(p)-1); memcpy(p,g2,3); }
}
