typedef struct {
    char reserved[0x338];
    int (*callback)(void *,int);
    void *context;
    char gap[0x20];
    int status;
} State;
void sub_140c0af80(State *);
void sub_140c0bf80(State *);
int sub_140c0b450(State *p) {
    if (!p->status) {
        sub_140c0af80(p);
        sub_140c0bf80(p);
    }
    return p->callback(p->context,p->status);
}
