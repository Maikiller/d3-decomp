typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
X char* sub_1401fc8b0(int); X void sub_1401fceb0(char*,int); X char* sub_140175880(char*,int,i64,int);
X char* strcpy(char*,const char*);
#pragma intrinsic(strcpy)
X char* sub_1401fd9f0(char* p, int a, int b){
  if(a==b) return p;
  if(a<=0x28){ if(b<=0x28) return p; }
  else if(b>0x28) return sub_140175880(p,0,b,4);
  char* q=sub_1401fc8b0(b);
  strcpy(q,p);
  sub_1401fceb0(p,a);
  return q;
}
