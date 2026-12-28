typedef unsigned __int64 u64;
extern u64 sub_140c1d950(char*,u64,void*); extern u64 sub_140b9a0c0(char*,u64,void*);
u64 sub_140bbdc60(char *d, u64 n, void *a, void *b){ u64 r=sub_140c1d950(d,n,a); return r + sub_140b9a0c0(r<n ? d+r : d, r<n ? n-r : 0, b); }
