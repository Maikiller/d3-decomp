typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct N{ char pad[0x18]; N* next; N* child; };
X int sub_1401d3b50(N*,int);
static int sub_1401d3bf0(N* n, int k){
  if(n->child && k!=0x9e && k!=1 && sub_1401d3bf0(n->child,k)) return 1;
  return sub_1401d3b50(n->next,k);
}
__declspec(code_seg("hlp")) int use_(N* n){ return sub_1401d3bf0(n,0); }
