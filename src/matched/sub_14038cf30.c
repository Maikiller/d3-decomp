void F(void*);
void G(void);
void H(void);
void f(char *s) {
  F(s + 0x2e0);
  *(long long*)(s+0x930)=0; *(long long*)(s+0x918)=0; *(long long*)(s+0x938)=0; *(long long*)(s+0x920)=0; *(long long*)(s+0x940)=0; *(long long*)(s+0x928)=0;
  G(); H();
}
