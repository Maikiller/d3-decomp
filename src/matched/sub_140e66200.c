typedef unsigned long long u64;
#pragma code_seg(".aux")
struct A { virtual void v(); int type; int b; __forceinline A() : type(5), b(0) {} ~A(); };
struct B : A { u64 q; __forceinline B() : q(2) {} ~B(); };
#pragma code_seg()
struct S : B { S(); };
S::S() {
  type = 4; q = 1;
  char *s = (char*)this;
  *(u64*)(s+0x1c)=0; *(int*)(s+0x18)=0; *(u64*)(s+0x30)=0; *(u64*)(s+0x24)=0;
}
