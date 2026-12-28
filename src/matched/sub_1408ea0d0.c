extern "C" char sub_14071e310(void*);
bool sub_1408ea0d0(char* p){
  if ((*(unsigned*)(p+0x10) & 0x75) == 0x75) return sub_14071e310(p+0x40) != 0;
  return false;
}
