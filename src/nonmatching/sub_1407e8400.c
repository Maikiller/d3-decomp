void sub_1408a0310(void*);
void sub_1408a0480(void*,void*,void*);
void sub_1408a0bc0(void*);
void *sub_1407744b0(int);
struct G { void *p; __forceinline G(void*x):p(x){ sub_1408a0310(p); } __forceinline ~G(){ sub_1408a0bc0(p); } };
struct VT { char p[0x190]; void (*f190)(void*,int); };
void sub_1407e8400(char*o,void*b,int c){
  __int64 old=*(__int64*)(o+0xd8);
  void *r=sub_1407744b0(c);
  void *s;
  if(r && (s=*(void**)((char*)r+0x190))!=0){
    G g(s);
    sub_1408a0480(g.p,b,o+0xd8);
  } else {
    *(__int64*)(o+0xd8)=-1;
  }
  if((int)old!=*(int*)(o+0xd8)) (*(VT**)o)->f190(o,(int)old);
}
