extern "C" char sub_14071e310(void*);
bool sub_1409aae90(char* p){
  if ((*(unsigned*)(p+0x10) & 0x6) == 0x6) return sub_14071e310(p+0x30) != 0;
  return false;
}
