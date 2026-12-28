extern const unsigned char g1[];
int f(const unsigned char* s, int n){
  int c=0; int u=0;
  if(*s){
    __int64 i=0;
    do{
      if(i>=n) break;
      c++;
      if(g1[s[i]]){ u++; i++; }
      u++;
      i++;
    }while(s[i]);
  }
  return u!=n ? -c : c;
}
