struct Item { char data[720]; ~Item() noexcept(false); };
extern "C" void sub_140209bb0(Item *first, Item *last)
{
    for (; first != last; ++first)
        first->~Item();
}
