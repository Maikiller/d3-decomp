extern char *sub_140344e10(void*,int,int); extern char sub_1406e9dc0(char*);
int sub_1403450f0(void *a, int f){ char *p=sub_140344e10(a,20,1); if(!p || sub_1406e9dc0(p)) return 0; if(f && (p[0x14]&3)) return 0; return 1; }
