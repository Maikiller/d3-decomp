int chk(int,int,int);
void lg(int,int,int,const char*, void*);
void h(void*, int, void**);
void f(void* u, void** a){
  if (chk(2,3,0)) lg(2,3,0,"x",*a);
  void** volatile pp;
  void* out;
  pp = &out;
  out = 0;
  h(*a, 1, &out);
}
