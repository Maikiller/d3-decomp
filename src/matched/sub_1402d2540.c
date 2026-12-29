typedef __int64 i64;
typedef int *P;
extern "C" P sub_1401929f0(P, P, P, void *);
struct Pr{void*p;};__forceinline P g(P first,P mid,P last,Pr pr){ void*cmp=pr.p; i64 step=(last-first+1)/8; P a=sub_1401929f0(first,first+step,first+step*2,cmp); P b=sub_1401929f0(mid-step,mid,mid+step,cmp); P c=sub_1401929f0(last-step*2,last-step,last,cmp); return sub_1401929f0(a,b,c,cmp); }
extern "C" P sub_1402d2540(P first,P end,Pr pr){ P mid=first+(end-first)/2; return g(first, mid, --end, pr); }
