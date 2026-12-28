__forceinline int isx(unsigned char c){ return (c>='0'&&c<='9') || (c>='a'&&c<='f') || (c>='A'&&c<='F'); }
__forceinline unsigned char hv(unsigned char c){ if(c>='0'&&c<='9') return c-'0'; if(c>='a'&&c<='f') return c-'a'+10; if(c>='A'&&c<='F') return c-'A'+10; return 0; }
__int64 f(unsigned char *out, unsigned __int64 n, const char *s, unsigned __int64 len){ if(!s||!len) return 0; const char *p=s; unsigned __int64 i=0; while(i<n && (unsigned __int64)(p-s)<len-1 && *p && isx(p[0]) && isx(p[1])){ out[i]=(hv(p[0])<<4)+hv(p[1]); p+=2; i++; } return (p-s)/2; }
