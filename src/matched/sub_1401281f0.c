extern int (*getFlags)(void), (*check)(void *, char *, int);
extern void (*setFlags)(int), *(*current)(void);
extern char data[];
bool f(void) {
    setFlags(getFlags() | 0x214);
    return check(current(), data, 1) != 0;
}
