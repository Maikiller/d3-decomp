#include <string.h>
#pragma intrinsic(strcmp)
extern char *F(void *);
int f(char *a, char *b) { return strcmp(F(a + 112), F(b + 112)); }
