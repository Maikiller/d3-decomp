typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct Str{ const char* p; char buf[0x200]; };
X void sub_1401ba4e0(Str*, const char*, const void*);
X Str* sub_1401ba3b0();
struct Obj{ virtual void a(); virtual void b(); virtual void c(); virtual void v18(); virtual void v20(); };
struct Big{ char pad[0x218]; Str s; };
X Big* sub_140194dc0();
X int sub_14019cd20(Str*);
X Obj* sub_140197d90(Str*);
X void sub_14019c780(Str* n){
  Big* big=sub_140194dc0(); Str& cur=big->s;
  if(n->p==cur.p) return;
  Str tmp; sub_1401ba4e0(&tmp,cur.p,big->s.buf);
  if(&cur!=n) sub_1401ba4e0(&cur,n->p,n->buf);
  if(sub_14019cd20(&tmp)) sub_140197d90(&tmp)->v18();
  if(sub_14019cd20(&cur)) sub_140197d90(&cur)->v20();
}
