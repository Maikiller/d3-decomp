struct P { virtual void s0(); };
struct V66 { virtual void s(); };
extern void F(void*, int);
typedef int (*Fn0)(void*);
typedef void (*Fn1)(void*, int, void*, int);
struct S { void** vt; };
void f(struct S* s){
  int i=((Fn0)s->vt[0x330/8])(s);
  char* o=(char*)s + (long long)i*0x30a0;
  char buf[16];
  void* p;
  F(buf,16);
  p=*(void**)(o+0x908);
  ((Fn1)(*(void***)p)[0x108/8])(p,2,buf,0);
  *(long long*)(o+0x918)=0;
  *(long long*)(o+0x920)=0;
  *(long long*)(o+0x928)=0;
}
