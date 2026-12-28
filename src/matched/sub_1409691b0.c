extern "C" char sub_140adc920(void*);
bool sub_1409691b0(char* p){
  if ((*(unsigned*)(p+0x30) & 0x7) == 0x7) return sub_140adc920(p+0x8) != 0;
  return false;
}
