void sub_140171830(int,const char*,int,int);
__declspec(noreturn) void sub_140176250(int);
extern const char str_a[];
int sub_1408e73c0(void*,int*,void*);
int sub_1408e5ca0(void*a,int*p,void*c){
  switch(*p){
  case 2: case 8: return sub_1408e73c0(a,p,c);
  case 1: case 3: case 4: case 5: case 6: case 7: case 9: case 10: case 11: case 12: return 0;
  default: sub_140171830(0,str_a,0x543,1); sub_140176250(1);
  }
}
