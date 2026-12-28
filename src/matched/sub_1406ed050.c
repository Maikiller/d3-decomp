typedef unsigned __int64 u64;
__declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long G_141707b10;
int sub_1406ed050(int b) { u64 ***p = (u64 ***)TlsGetValue(G_141707b10); return ((**p)[3] >> b) & 1; }
