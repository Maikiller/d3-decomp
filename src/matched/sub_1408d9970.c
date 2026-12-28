extern "C" char sub_14071e310(void*);
bool sub_1408d9970(char* p){
  if ((*(unsigned*)(p+0x10) & 0x3) == 0x3) return sub_14071e310(p+0x20) != 0;
  return false;
}
