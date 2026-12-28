typedef struct { float x; unsigned __int64 y; unsigned z; } Q;
typedef struct O O;
typedef struct VT { char p[0x50]; void (*f50)(O*,void*); } VT;
struct O { VT *vt; };
void sub_140775160(void*,void*,int,int);
void sub_1407e5b10(O*,unsigned,void*);
void sub_1407e6c70(O*,void*);
int sub_1408a28c0(void*,int,void*,int,unsigned short,int,float*,void*);
int sub_1407e59a0(O*o,unsigned*p){
  float pos[4]; int h[2]; float box[8]; unsigned short m[4]; float t; float hit[4];
  o->vt->f50(o,pos);
  sub_140775160(pos,h,0,0);
  if(h[1]==-1){ *p=0; return 1; }
  sub_1407e5b10(o,*p,box);
  sub_1407e6c70(o,m);
  if(sub_1408a28c0(pos,*(int*)((char*)pos+0xc),box,m[0],m[1],0,&t,hit)){
    pos[1]=0; pos[2]=0; pos[3]=0;
    pos[0]=(float)*p*t;
    if(pos[0]<0.0f) ;
    *p=(int)pos[0]-1;
    return 1;
  }
  return 0;
}
