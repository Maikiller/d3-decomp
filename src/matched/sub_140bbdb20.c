extern char sub_140bbdf10(void*,void*,void*);
extern void sub_140c1ad60(const char*,int,const char*,int,const char*,const char*);
char sub_140bbdb20(const char* key, void* a, void* b, void* c){
  if (!sub_140bbdf10(a,b,c)) { sub_140c1ad60("tact",4,"",0,"Invalid CDN config. Missing or invalid value for key '%s'.",key); return 0; }
  return 1;
}
