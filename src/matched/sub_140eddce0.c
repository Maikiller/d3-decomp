/* flags: /O2 /GS- */
typedef __int64 I; extern I c1(void); extern I c2(void);
void sub_140eddce0(char *p){ *(I*)(p+24)=c1(); *(I*)(p+56)=c2(); }
