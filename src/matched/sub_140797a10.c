extern "C" char sub_14071e310(void*);
bool sub_140797a10(char* p){
  if ((*(unsigned*)(p+0x10) & 0xb) == 0xb) return sub_14071e310(p+0x20) != 0;
  return false;
}
