extern char *sub_140344e10(void*,int,int); extern char sub_1406e9dc0(char*);
int sub_140345090(void *a, int f){ char *p=sub_140344e10(a,22,1); if(!p || sub_1406e9dc0(p)) return 0; if(f && (p[0x14]&3)) return 0; return 1; }
