struct Item { char data[32]; ~Item() noexcept(false); };
extern "C" void sub_1401f7c80(Item *first, Item *last)
{
    for (; first != last; ++first)
        first->~Item();
}
