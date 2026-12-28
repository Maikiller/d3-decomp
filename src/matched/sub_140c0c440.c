typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
struct St { u64 q[10]; };
struct S { char a[0x38]; St st; char b[8]; u64 end; St get(); };
St S::get(){ st.q[1]=end-st.q[4]; return st; }
