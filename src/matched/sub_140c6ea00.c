typedef unsigned __int64 u64;
void sub_140c6ea00(unsigned char* d, const unsigned char* s, u64 n){ u64 i; for(i = 0; i < n; i++){ d[i*2] = s[i]; d[i*2+1] = 0; } }
