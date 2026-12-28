typedef void (*fn)(void*);
void f(char*o, int k){
  if(*(int*)(o+0x1220)==k && *(int*)(o+0x1240)==0) return;
  void*p=*(void**)(o+0x4c8);
  (*(fn*)(*(char**)p+0x60))(p);
  *(int*)(o+0x1220)=k; *(int*)(o+0x1240)=0;
}
