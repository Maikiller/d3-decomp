typedef void (*fn)(void*,int,int);
void f(char*o, int k){
  int m=1;
  switch(k){ case 1: m=1; break; case 2: m=2; break; case 3: m=3; break; }
  void*p=*(void**)(o+0x4c8);
  (*(fn*)(*(char**)p+0x1c8))(p,0x16,m);
}
