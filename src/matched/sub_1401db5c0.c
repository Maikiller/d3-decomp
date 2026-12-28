typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct V{ u32 a,b; };
X V g_1413e1fe0; X void sub_1401dfdf0(void*); X u32 sub_140701fe0(int); X void sub_1401db550(void*,V*,V*,int);
__declspec(code_seg("hlp")) static __forceinline int id(int n){ switch(n){ case 8: return 0x24a; case 9: return 0x249; case 10: return 0x24b; case 11: return 0x24c; default: return 0x23e; } }
X void sub_1401db5c0(void* o, int n){
  sub_1401dfdf0(o);
  u64 q=*(u64*)&g_1413e1fe0;
  *(u32*)&q=sub_140701fe0(id(n));
  sub_1401db550(o,(V*)&q,&g_1413e1fe0,0);
}
