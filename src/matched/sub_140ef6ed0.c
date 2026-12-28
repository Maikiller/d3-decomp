/* flags: /O2 /GS- */
typedef __int64 I; extern I c1(void); extern I c2(void);
void sub_140ef6ed0(char *p){ *(I*)(p+56)=c1(); *(I*)(p+64)=c2(); }
