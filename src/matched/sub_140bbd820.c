extern char sub_140bbdd30(void*,void*,void*);
extern void sub_140c1ad60(const char*,int,const char*,int,const char*,const char*);
char sub_140bbd820(const char* key, void* a, void* b, void* c){
  if (!sub_140bbdd30(a,b,c)) { sub_140c1ad60("tact",4,"",0,"Invalid build config. Missing or invalid value for key '%s'.",key); return 0; }
  return 1;
}
