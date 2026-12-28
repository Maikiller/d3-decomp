#pragma code_seg(".aux")
struct B { virtual void v(); int type; int b; __forceinline B() : type(5), b(0) {} ~B(); };
#pragma code_seg()
typedef unsigned long long u64;
struct S : B { u64 p10, p18, d20, d28, d30, d38; int d40; u64 d44; int p4c; u64 d50, d58; char d60; S(); };
S::S() {
  type = 3;
  char *s = (char*)this;
  *(u64*)(s+0x44)=0; *(u64*)(s+0x38)=0; *(int*)(s+0x40)=0; *(u64*)(s+0x20)=0; *(u64*)(s+0x30)=0; *(u64*)(s+0x28)=0;
  *(int*)(s+0xc)=0x3d066219; *(u64*)(s+0x58)=0; s[0x60]=0;
}
