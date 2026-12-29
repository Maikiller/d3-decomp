struct Ret { void *p; ~Ret(); };
struct Data { Ret sub_14071a540(); };
struct Owner { void *header; Data *data; Ret sub_14071a480(); };
Ret Owner::sub_14071a480() { return data->sub_14071a540(); }
