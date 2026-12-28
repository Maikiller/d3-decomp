extern int g1;
extern int F(void*);
extern void* G(void*);
extern void H(void*,int);
void f(char* o){
  char* s=o+0x1470;
  if(F(s)){
    void* p=G(s);
    H(p,g1);
    (*(void(**)(void*,int))(*(char**)p+0x48))(p,1);
  }
}
