extern "C" int sub_1402985c0(void*); extern "C" void* sub_1402980f0(void*,int); extern "C" void sub_140207220(void*,void*,void*); extern "C" void sub_1402984f0(void*,void*);
void* sub_1402977c0(void* t, void* a, void* b){
  if (!sub_1402985c0(t)) return 0;
  void* n = sub_1402980f0(t,1);
  sub_140207220(n,a,b);
  sub_1402984f0(t,n);
  return n;
}
