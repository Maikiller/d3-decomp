struct Member { char data[0x18]; ~Member(); };
struct Temp { void *head; Member member; Temp(); };
extern void sub_1406418a0(void *, int, Temp *);
void sub_1406436e0(void *p) {
    Temp temp;
    sub_1406418a0(p, 0, &temp);
}
