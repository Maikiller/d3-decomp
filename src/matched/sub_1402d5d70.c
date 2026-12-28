class State {
public:
    void *ptr;
    __int64 mode;
    State() : ptr(0), mode(0) {}
};
extern State *sub_14166ef40;
void *operator new(unsigned __int64) noexcept;

void sub_1402d5d70()
{
    sub_14166ef40 = new State;
}
