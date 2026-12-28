inline void *operator new(unsigned __int64, void *ptr) { return ptr; }
class sub_140eaff50 {
public:
    char data[120];
    sub_140eaff50(int, int);
    ~sub_140eaff50();
};
struct State {
    sub_140eaff50 base;
    int count;
    void *ptr;
    State() : base(16, 0), count(1), ptr(0) {}
};
extern State sub_141863b30;
extern void sub_140fc00e0(void);
extern int sub_140c71174(void (*)());

void sub_14010b920()
{
    new (&sub_141863b30) State;
    sub_140c71174(sub_140fc00e0);
}
