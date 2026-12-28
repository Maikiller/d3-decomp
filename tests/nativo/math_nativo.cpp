// Uso: math_nativo <exe> <casos>. Compilar: g++ -std=c++20 -O2 -ffp-contract=off -fno-math-errno -Iinclude tests/nativo/math_nativo.cpp src/portable/math_anim.cpp
// Roda as originais nativamente (funções puras, sem import) e compara bits com as nossas.
#include "d3priv/math_anim.hpp"
#include <sys/mman.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <random>
#include <vector>
#include <fstream>
#include <iterator>
#define MS __attribute__((ms_abi))
using u32=unsigned;
int main(int c,char**v){
  std::ifstream f(v[1],std::ios::binary); std::vector<char> d((std::istreambuf_iterator<char>(f)),{});
  auto r=[&](size_t o){u32 x;memcpy(&x,&d[o],4);return x;};
  size_t pe=r(0x3c),op=pe+24; unsigned short ns,so; memcpy(&ns,&d[pe+6],2); memcpy(&so,&d[pe+20],2);
  char*b=(char*)mmap((void*)0x140000000,r(op+56),PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0); if(b!=(char*)0x140000000) return 2;
  for(int i=0;i<ns;i++){size_t s=op+so+40*i; memcpy(b+r(s+12),&d[r(s+20)],std::min(r(s+8),r(s+16)));}
  mprotect(b,r(op+56),PROT_READ|PROT_EXEC);
  auto dot=(float(MS*)(const float*,const float*,float*))0x14018c1b0; auto nl=(void(MS*)(const float*,const float*,float,float*))0x14018c0d0; auto mq=(void(MS*)(float*,const float*))0x14018ab00;
  std::mt19937_64 g(7); std::uniform_real_distribution<float> U(-1,1),T01(0,1),P(-300,300);
  u32 esp[]={0,0x80000000,0x3f800000,0xbf800000,0x7f800000,0xff800000,0x7fc00000,0x7fc0dead,0xffc00000,0x7f800001,0x7fabcdef,1,0x807fffff,0x800000,0x7f7fffff,0x34000000};
  auto E=[&]{float x;u32 u=(g()&1)?esp[g()%16]:(u32)g();memcpy(&x,&u,4);return x;};
  auto nan=[](const float*p,const float*q,int n){for(int i=0;i<n;i++) if(memcmp(p+i,q+i,4)&&!(std::isnan(p[i])&&std::isnan(q[i])))return false;return true;};
  const char*nm[]={"dot","nlerp","mat2quat"};
  for(int modo=0;modo<2;modo++) for(int k=0;k<3;k++){ long N=modo?1000000:atol(v[2]),dif=0,pay=0;
    for(long n=0;n<N;n++){ float a[4],q[4],m[9],o[5]={0},w[5]={0},t;
      if(modo){for(auto&x:a)x=E();for(auto&x:q)x=E();for(auto&x:m)x=E();t=E();}
      else{ for(auto*p:{a,q}){float s=0;for(int i=0;i<4;i++){p[i]=U(g);s+=p[i]*p[i];}s=std::sqrt(s);for(int i=0;i<4;i++)p[i]/=s;} t=T01(g);
        float x=q[0],y=q[1],z=q[2],h=q[3]; float M[9]={1-2*(y*y+z*z),2*(x*y+h*z),2*(x*z-h*y),2*(x*y-h*z),1-2*(x*x+z*z),2*(y*z+h*x),2*(x*z+h*y),2*(y*z-h*x),1-2*(x*x+y*y)}; memcpy(m,M,sizeof M);}
      if(k==0){o[4]=dot(a,q,o);w[4]=d3priv::quat_dot_sinal(a,q,w);} else if(k==1){ int al=n%3; float a1[4],b1[4],a2[4],b2[4];memcpy(a1,a,16);memcpy(b1,q,16);memcpy(a2,a,16);memcpy(b2,q,16);
        float*x=al==0?o:al==1?a1:b1,*y=al==0?w:al==1?a2:b2; nl(a1,b1,t,x);d3priv::quat_nlerp(a2,b2,t,y); if(al){memcpy(o,x,16);memcpy(w,y,16);} } else {mq(o,m);d3priv::matriz_para_quaternion(w,m);}
      if(memcmp(o,w,20)){ if(nan(o,w,5))pay++; else dif++; } }
    printf("%-8s %-9s %9ld casos: %ld diferencas, %ld so no conteudo do NaN\n",nm[k],modo?"extremos":"comuns",N,dif,pay);}
}
