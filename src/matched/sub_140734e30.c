typedef unsigned long long u64; typedef unsigned u32; typedef unsigned char u8;
struct V4{u32 x,y,z,w;
#pragma code_seg(".aux")
__forceinline bool eq(const V4& o)const{ return o.y==y && o.z==z && o.x==x && o.w==w; }
#pragma code_seg()
}; struct S{V4 v[8]; u32 a[4]; int eq(const S& r)const;}; int S::eq(const S& r)const{ for(int i=0;i<8;i++) if(!r.v[i].eq(v[i])) return 0; for(int i=0;i<4;i++) if(a[i]!=r.a[i]) return 0; return 1; }