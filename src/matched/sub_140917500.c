typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
u8 sub_140917500(u8 *t, u64 n){ u64 lim=*(u64*)(t+0xd0); if(!lim) return 1; { u64 u = *(u64*)(t+0xc8) + n; u8 ok = u<=lim; if (ok) *(u64*)(t+0xc8)=u; return ok; } }
