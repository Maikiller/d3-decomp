typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct B{ char d[0x18]; }; 
struct Sg{ char d[0x18]; Sg(const char*); };
struct Xx{ char d[0x10]; }; struct Y{ char d[0x210]; };
X void sub_1401fe9f0(Xx*); X const char* sub_14017dce0(void*); X int sub_1406f27d0(const char*,Xx*); X void sub_140218990(Xx*);
X int sub_14019bdc0(void*,const char*,int,void*,Y*,Str*,int,int);
X void sub_1402158f0(Y*,Sg);
X char g_140fea2d0[];
X int sub_1401faf70(char* o, void* b, char* c){
  Xx x; sub_1401fe9f0(&x);
  if(sub_1406f27d0(sub_14017dce0(b),&x)){
    sub_140218990(&x);
    Y y;
    if(sub_14019bdc0(o+0x30,g_140fea2d0,F(int,o,0x450),c+0x18,&y,sub_1401ba3b0(),0,1)){
      sub_1402158f0(&y,Sg(""));
      return 1;
    }
  }
  return 0;
}
