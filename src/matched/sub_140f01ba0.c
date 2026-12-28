/* flags: /O2 /GS- */
typedef __int64 I; extern I c1(void); extern I c2(void);
void sub_140f01ba0(char *p){ *(I*)(p+24)=c1(); *(I*)(p+40)=c2(); }
