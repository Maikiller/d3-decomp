struct Item { char data[104]; ~Item() noexcept(false); };
extern "C" void sub_140209dc0(Item *first, Item *last)
{
    for (; first != last; ++first)
        first->~Item();
}
