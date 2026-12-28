/* flags: /O2 /GS- */
typedef __int64 I; extern I c1(void); extern I c2(void);
void sub_140aa3b30(char *p){ *(I*)(p+56)=c1(); *(I*)(p+88)=c2(); }
