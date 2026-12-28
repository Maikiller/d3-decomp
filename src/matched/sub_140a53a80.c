/* flags: /O2 /GS- */
typedef __int64 I; extern I c1(void); extern I c2(void);
void sub_140a53a80(char *p){ *(I*)(p+80)=c1(); *(I*)(p+88)=c2(); }
