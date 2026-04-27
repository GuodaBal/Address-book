#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linked_list.h"

static struct Address* create_address_node(char *address_line, const char *delimeter);
static int compare_name_to_string(const struct Address *node, const char* name);
static int compare_surname_to_string(const struct Address *node, const char* surname);
static int compare_email_to_string(const struct Address *node, const char* email);
static int compare_phone_number_to_string(const struct Address *node, const char* phone_number);

extern void load_addresses(FILE *file, struct Address **list, const char *delimeter)
{
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        struct Address *address = NULL;
        if(strcmp(line, "\n") == 0) {
            continue;
        }
        
        address = create_address_node(line, delimeter);
        if (address != NULL) {
            add_to_list(list, address);
        }
    }
}

static struct Address* create_address_node(char *address_line, const char *delimeter)
{
    struct Address *address = NULL;
    const char *name = strtok(address_line, delimeter);
    const char *surname = strtok(NULL, delimeter);
    const char *email = strtok(NULL, delimeter);
    char *phone_number = strtok(NULL, delimeter);

    phone_number[strcspn(phone_number, "\n")] = '\0';

    address = create_node(name, surname, email, phone_number);

    return address;
}

extern struct Address* create_node(const char *name, const char *surname, const char *email, const char *phone_number)
{
    struct Address *address = NULL;
    address = (struct Address*) malloc(sizeof(struct Address));
    if (address == NULL) {
        return NULL;
    }
    strncpy(address->name, name, sizeof(address->name));
    strncpy(address->surname, surname, sizeof(address->surname));
    strncpy(address->email, email, sizeof(address->email));
    strncpy(address->phone_number, phone_number, sizeof(address->phone_number));

    address->name[sizeof(address->name)-1] = '\0';
    address->surname[sizeof(address->surname)-1] = '\0';
    address->email[sizeof(address->email)-1] = '\0';
    address->phone_number[sizeof(address->phone_number)-1] = '\0';

    address->next = NULL;
    return address;
}

extern void add_to_list(struct Address **list, struct Address *node)
{
    struct Address* temp = *list;
    if (temp == NULL) {
        *list = node;
        return; 
    }

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = node;
}

extern void print_list(struct Address *list)
{
    struct Address *temp = list;
    if (temp == NULL){
        printf("Address book is empty\n");
        return;
    }
    while (temp != NULL) {
        print_single_address(temp);
        temp = temp->next;
    }
}

extern void print_single_address(const struct Address *address)
{
    if (address == NULL){
        printf("No address found\n");
        return;
    }
    printf("%s %s %s %s \n", address->name, address->surname, address->email, address->phone_number);
}

extern void delete_list(struct Address **list)
{
    struct Address *to_delete = *list;
    while (*list != NULL) {
        *list = (*(list))->next;
        free(to_delete);
        to_delete = *list;
    }
}

extern int delete_address_by_position(struct Address **list, int pos){
    struct Address *temp = *list;
    enum Return_code rc = SUCCESS;
    if(pos == 1){
        struct Address *to_delete = temp;
        *list=(*list)->next;
        free(to_delete);
        return rc;
    }

    int i = 1;
    while (i != (pos - 1) && temp != NULL) {
        temp = temp->next;
        i++;
    }

    if(temp == NULL || temp->next == NULL){
        rc = OUT_OF_BOUNDS;
        return rc;
    }

     struct Address *to_delete = temp->next;

    if(to_delete->next == NULL)
        temp->next = NULL;
    else temp->next=to_delete->next;

    free(to_delete);
    return rc;
}

extern struct Address* find_address_by_position(struct Address *list, int pos)
{
    struct Address *temp = list;

    int i = 1;
    while (i != pos && temp != NULL) {
        temp = temp->next;
        i++;
    }

    if(temp == NULL){
        return NULL;
    }

    return temp;
}

extern struct Address** find_addresses_by_property(struct Address *list, enum Find_by property, char* search_term)
{
    struct Address **found = malloc(sizeof(struct Address));
    if (found == NULL){
        return NULL;
    }
    *found = NULL;
    struct Address *temp = list;
    int (*comparison_function)(const struct Address*, const char*);
    switch(property){
        case NAME:
            comparison_function = compare_name_to_string;
            break;
        case SURNAME:
            comparison_function = compare_surname_to_string;
            break;
        case EMAIL:
            comparison_function = compare_email_to_string;
            break;
        case PHONE_NUMBER:
            comparison_function = compare_phone_number_to_string;
            break;
        default:
            return NULL;
    }
    
    while (temp != NULL) {
        if (comparison_function(temp, search_term) == 0){
            struct Address *copy = create_node(temp->name, temp->surname, temp->email, temp->phone_number);
            if(*found == NULL)
                *found = copy;
            else
                add_to_list(found, copy);
        }
        temp = temp->next;
    }

    if(*found == NULL){
        return NULL;
    }

    return found;
}

static int compare_name_to_string(const struct Address *node, const char* name)
{
    return strcmp(node->name,name);
}

static int compare_surname_to_string(const struct Address *node, const char* surname)
{
    return strcmp(node->surname,surname);
}

static int compare_email_to_string(const struct Address *node, const char* email)
{
    return strcmp(node->email,email);
}

static int compare_phone_number_to_string(const struct Address *node, const char* phone_number)
{
    return strcmp(node->phone_number,phone_number);
}

extern int insert_address_by_position(struct Address **list, struct Address *node, int pos)
{
    enum Return_code rc = SUCCESS;
    struct Address *temp = *list;

    if (pos == 1){
        node->next = temp;
        *list = node;
        return rc;
    }

    int i = 1;
    while (i != (pos - 1) && temp != NULL) {
        temp = temp->next;
        i++;
    }

    if(temp == NULL){
        rc = OUT_OF_BOUNDS;
        return rc;
    }

    if(temp->next != NULL){
        node->next = temp->next;
    }
    temp->next = node;
    return rc;
}