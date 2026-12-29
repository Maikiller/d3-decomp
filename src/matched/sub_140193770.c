extern "C" { void *sub_1401748f0(void *, int); void sub_140193d20(void *); }
struct P { void *v; ~P() { v = 0; } };
struct NB { P value; __int64 index; P link; ~NB() { sub_140193d20(this); } };
struct Node : NB {};
struct H { void *head; ~H() { head = 0; } };
struct L : H { int count; Node node; ~L() { count = 0; head = sub_1401748f0(&node, 0); } }; struct Top { L l; };
struct sub_140173530 { ~sub_140173530(); };
extern "C" void sub_140194740(void *);
struct sub_140193770 {
    char prefix[0x10];
    Top list;
    char gap[0x10];
    sub_140173530 tail;
    ~sub_140193770();
};
sub_140193770::~sub_140193770() { sub_140194740(this); }
