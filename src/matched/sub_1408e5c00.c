void sub_140171830(int,const char*,int,int);
__declspec(noreturn) void sub_140176250(int);
extern const char str_a[];
int sub_1408e5c00(int k){
  switch(k){
  case 1: return 0x14;
  case 2: case 3: case 4: case 5: case 8: return 0xa;
  case 6: case 7: case 9: case 10: case 11: case 12: return 8;
  default: sub_140171830(0,str_a,0x4d1,1); sub_140176250(1);
  }
}
