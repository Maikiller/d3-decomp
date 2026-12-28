extern "C" char sub_14071e310(void*);
bool sub_140eddd30(char* p){
  if ((*(unsigned*)(p+0x10) & 0x6) == 0x6) return sub_14071e310(p+0x40) != 0;
  return false;
}
