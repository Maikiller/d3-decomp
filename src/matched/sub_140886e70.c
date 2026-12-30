#include <string.h>
typedef struct { __int64 values[2]; } Key;
typedef struct { int type; double data[14]; } Result;
extern void sub_140569f90(char *, char *, Key *);
extern void *g_1417baf28;
extern unsigned char sub_140b79330(void *, Key *, unsigned char, Result *, int);
extern int sub_140170f40(int, int, int);
extern void *sub_140b7b7b0(unsigned char);
extern char g_1410cefb0[];
extern void sub_140170df0(int, int, int, char *, void *);
__int64 sub_140886e70(char *p) {
    Key key = {0};
    sub_140569f90(p, p + 0x10, &key);
    Result result;
    memset(result.data, 0, sizeof(result.data));
    result.type = 0;
    unsigned char error = sub_140b79330(g_1417baf28, &key, 0x10, &result, 1);
    if (!error) return *(unsigned *)((char *)&result + 0x2c);
    if (sub_140170f40(5, 3, 0))
        sub_140170df0(5, 3, 0, g_1410cefb0, sub_140b7b7b0(error));
    return -1;
}
