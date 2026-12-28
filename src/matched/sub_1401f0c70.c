typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Buf{ char d[0x18]; Buf(); ~Buf(); };
X void sub_14017dbf0(Buf*,const char*); X const char* sub_14017dce0(Buf*);
X void sub_1401f32d0(const char*,int,int,void*);
X u64 strlen(const char*);
#pragma intrinsic(strlen)
struct __declspec(code_seg("hlp")) Q4{ u64 a,b,c,d; __forceinline Q4():a(0),b(0),c(0),d(0){} };
struct S{ const char* p; Buf b; int len; Q4 q; int f48; int f4c; int f50;
  S(const char*,int,int); };
X int sub_1401f1560(S*); X int sub_1401f15a0(S*); X void sub_1401f1490(S*);
S::S(const char* s,int a,int copy):p(0),len(0),f48(0),f4c(0),f50(0){
  if(!s){ p=sub_14017dce0(&b); }
  else {
    len=(int)strlen(s);
    if(copy){ sub_14017dbf0(&b,s); s=p=sub_14017dce0(&b); } else p=s;
    sub_1401f32d0(s,len,a,&q);
    f4c=sub_1401f1560(this);
    f50=sub_1401f15a0(this);
  }
  sub_1401f1490(this);
}
