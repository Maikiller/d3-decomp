typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
X char* strchr_(const char*,int);
X u64 strlen(const char*);
#pragma intrinsic(strlen)
X void sub_14010fb00(char*,const char*,u64);
__declspec(dllimport) double atof_(const char*);
X void sub_1401e2ce0(float* out, const char** pp){
  const char* s=*pp;
  if((int)strlen(s)){
    char* c=strchr_(s,',');
    const char* next; double v;
    if(c){ char t[16]; sub_14010fb00(t,*pp,c-*pp+1); v=atof_(t); next=c+1; }
    else { v=atof_(s); next=""; }
    *out=(float)v; *pp=next;
  }
}
