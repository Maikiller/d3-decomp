#include <string.h>
extern char A, B;
extern int C;
extern char Buf[];
void sub_14058db90(void)
{
    B = 0;
    if (!A) {
        C = 0;
        memset(Buf, 0, 0xa00);
    }
}
