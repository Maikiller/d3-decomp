typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Buf{ char d[0x18]; };
X void sub_14017dba0(Buf*,Buf*); X const char* sub_14017dce0(Buf*); X u64 sub_14017e180(Buf*);
struct Q4{ u64 a,b,c,d; };
struct S{ const char* p; Buf b; int len; Q4 q; int f48; int f4c; int f50; };
X void sub_1401f1400(S*); X void sub_1401f0ff0(Q4*,Q4*); X void sub_1401f1490(S*);
X S* sub_1401f1130(S* t, S* o){
  if(o!=t){
    sub_1401f1400(t);
    t->len=o->len; t->f48=o->f48;
    const char* p;
    if(sub_14017e180(&o->b)){ sub_14017dba0(&t->b,&o->b); p=sub_14017dce0(&t->b); }
    else p=o->p;
    t->p=p;
    sub_1401f0ff0(&t->q,&o->q);
    t->f4c=o->f4c; t->f50=o->f50;
    sub_1401f1490(t);
  }
  return t;
}
