#include "linked_list.h"

enum action{
    DISPLAY_ALL = 1,
    ADD_TO_END,
    INSERT,
    DELETE_ONE,
    DELETE_ALL,
    FIND_BY_POS,
    FIND_BY_PROPERTY,
    EXIT
};

extern enum action get_next_action(struct Address **list);
extern void handle_add_to_end(struct Address **list);
extern void handle_insert(struct Address **list);
extern void handle_delete_one(struct Address **list);
extern void handle_find_by_pos(struct Address *list);
extern void handle_find_by_property(struct Address *list);
extern void handle_incorrect_input();