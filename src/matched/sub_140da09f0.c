struct S { char pad[0x18]; unsigned base; unsigned count; unsigned short* arr; };
int f(struct S* s, unsigned* p){
  int v=0;
  unsigned i;
  for(i = (*p+1 >= s->base ? *p+1 : s->base); i < s->base+s->count; i++){
    v=s->arr[i];
    if(v){ *p=i; return v; }
  }
  *p=0;
  return v;
}
