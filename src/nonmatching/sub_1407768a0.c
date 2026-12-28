void sub_1408892b0(int,unsigned*,int*);
int sub_140775fc0(void*,int);
int sub_1407768a0(void*o,int k){
  int a; unsigned b; int r=-1;
  if(k!=-1){
    switch(k){
    default: sub_1408892b0(k,&b,&a); if(sub_140775fc0(o,a)) return a; break;
    case 0x11080: if(sub_140775fc0(o,0x11441)) return 0x11441; break;
    case 0x11070: if(sub_140775fc0(o,0x11440)) return 0x11440; break;
    case 0x11068: if(sub_140775fc0(o,0x11461)) return 0x11461; break;
    case 0x11060: if(sub_140775fc0(o,0x11460)) r=0x11460; break;
    }
  }
  return r;
}
