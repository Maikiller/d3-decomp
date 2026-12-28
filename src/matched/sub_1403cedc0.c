int chk(void*);
int f(char* a, char* b){
  if (a != b && *(int*)(a+4) == *(int*)(b+4) && *(int*)(a+0x1c8) == *(int*)(b+0x1c8) && chk(a) && chk(b)) {
    float dx = *(float*)(a+0x40) - *(float*)(b+0x40);
    float dy = *(float*)(a+0x44) - *(float*)(b+0x44);
    float dz = *(float*)(a+0x48) - *(float*)(b+0x48);
    if (dy*dy + dx*dx + dz*dz < 0.0001f) {
      if (*(int*)(a+0x200) != *(int*)(b+0x200)) return 0;
      return 1;
    }
  }
  return 0;
}
