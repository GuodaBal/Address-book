struct Address{
    char name[30];
    char surname[30];
    char email[50];
    char phone_number[30];
    struct Address *next;
};
enum Find_by{
    NAME = 1,
    SURNAME,
    EMAIL,
    PHONE_NUMBER
};
enum Return_code {
    SUCCESS,
    OUT_OF_BOUNDS
};

extern void load_addresses(FILE *file, struct Address **list, const char *delimeter);
extern struct Address* create_node(const char *name, const char *surname, const char *email, const char *phone_number);
extern void add_to_list(struct Address **list, struct Address *node);
extern void print_list(struct Address *list);
extern void print_single_address(const struct Address *address);
extern void delete_list(struct Address **list);
extern int delete_address_by_position(struct Address **list, int pos);
extern struct Address* find_address_by_position(struct Address *list, int pos);
extern int insert_address_by_position(struct Address **list, struct Address *node, int pos);
extern struct Address* find_address_by_name(struct Address *list, char* name);
extern struct Address** find_addresses_by_property(struct Address *list, enum Find_by property, char* search_term);