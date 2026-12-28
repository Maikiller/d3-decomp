typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
X int sub_1401e4ba0(char* o, int* ev){
  switch(*ev){ case 4: return 1; case 5: return 1; case 6: return 1; case 7: return 1; case 8: return 1; case 9: return 1; default: return (F(u8,o,0x18)>>2)&1; }
}
