/* flags: /O2 /GS- */
typedef __int64 I; extern I c1(void); extern I c2(void);
void sub_140f19410(char *p){ *(I*)(p+24)=c1(); *(I*)(p+32)=c2(); }
