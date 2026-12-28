class sub_14051f5f0 {
public: char data[0xb0]; sub_14051f5f0(); ~sub_14051f5f0(); };
struct Item : sub_14051f5f0 {
    int id;
    Item() : id(-1) {}
};
extern Item *sub_14166ef30;
void *operator new(unsigned __int64) noexcept;

void sub_1402d2e00()
{
    sub_14166ef30 = new Item;
}
