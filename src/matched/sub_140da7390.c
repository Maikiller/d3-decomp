typedef struct N{struct N*a;struct N*next;}N;
void sub_140da7390(N**head,N*t){N*c=*head;N**l=head;while(c){if(c==t){*l=c->next;return;}l=&c->next;c=c->next;}}
