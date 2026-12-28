extern char sub_140bbddd0(void*,void*,void*);
extern void sub_140c1ad60(const char*,int,const char*,int,const char*,const char*);
char sub_140bbd940(const char* key, void* a, void* b, void* c){
  if (!sub_140bbddd0(a,b,c)) { sub_140c1ad60("tact",4,"",0,"Invalid keyring config. Missing or invalid value for key '%s'.",key); return 0; }
  return 1;
}
