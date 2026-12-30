#define I(p,n) (*(int *)((char *)(p) + (n)))
typedef void (*Callback)(int,int,char *);
extern int sub_140116020(char *);
void sub_140913780(char * p) {
    Callback callback = *(Callback *)(p+0xf8);
    if (callback) {
        int id = sub_140116020(p);
        callback(id,I(p,0xf0),p+0x108);
    }
}
