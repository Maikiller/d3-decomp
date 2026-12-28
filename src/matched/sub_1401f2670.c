struct It{ char p[8]; unsigned s; unsigned e; unsigned o; };
struct S{ char p[0x28]; It**v; unsigned __int64 n; };
unsigned f(S*s, unsigned x){
  unsigned acc=0;
  for(unsigned i=0;i<s->n;i++){
    It*it=s->v[i];
    if(x>=it->s+it->o) acc+=it->e-it->o;
  }
  return acc+x;
}
