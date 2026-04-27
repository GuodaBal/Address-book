#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include "user_interface.h"

static void print_options();
static void print_property_options();
static struct Address* create_new_address();
static void read_input_line(char *buffer, size_t size, char* prompt);
static void clear_input();

extern enum action get_next_action(struct Address **list)
{
    enum action next_action = 0;
    unsigned int tmp = 0;
    print_options();

    if (scanf("%u", &tmp) != 1){
        tmp = -1;
    }

    next_action = tmp;
    return next_action;
}

static void print_options()
{
    printf("\nEnter a number, according to what you'd like to do:\n");
    printf("1: Display all records in the address book\n");
    printf("2: Add new address to the end of the book\n");
    printf("3: Add new address to the book and choose where to place it\n");
    printf("4: Delete address by position\n");
    printf("5: Delete whole address book\n");
    printf("6: Find address by position\n");
    printf("7: Find addressess by name, surname, email or phone number\n");
    printf("8: Exit program\n");
}

extern void handle_add_to_end(struct Address **list)
{
    struct Address *address = NULL;
    address = create_new_address();
    
    if (address == NULL){
        printf("Failed to create new address\n");
        return;
    }

    add_to_list(list, address);
} 

extern void handle_insert(struct Address **list)
{
    struct Address *address = NULL;
    int pos = -1;
    address = create_new_address();
    
    if (address == NULL){
        printf("Failed to create new address\n");
        return;
    }

    printf("\nType in the position in which the new address should be inserted:\n");
    if (scanf("%i", &pos) != 1){
        handle_incorrect_input();
        return;
    }

    enum Return_code rc = insert_address_by_position(list, address, pos);
    if (rc == OUT_OF_BOUNDS){
        printf("Tried to insert out of bounds\n");
    }
} 

static struct Address* create_new_address()
{
    struct Address *address = NULL;

    char new_name[sizeof(address->name)] = "\n";
    char new_surname[sizeof(address->surname)] = "\n";
    char new_email[sizeof(address->email)] = "\n";
    char new_phone_number[sizeof(address->phone_number)] = "\n";

    clear_input();
    read_input_line(new_name, sizeof(new_name), "Type in the name of the new address:");
    read_input_line(new_surname, sizeof(new_surname), "Type in the surname of the new address:");
    read_input_line(new_email, sizeof(new_email), "Type in the email of the new address:");
    read_input_line(new_phone_number, sizeof(new_phone_number), "Type in the phone number of the new address:");
    
    address = create_node(new_name, new_surname, new_email, new_phone_number);

    return address;
}

static void read_input_line(char *buffer, size_t size, char* prompt)
{
    printf("%s\n", prompt);
    if (fgets(buffer, size, stdin)) {
        size_t len = strlen(buffer);
        if (len > 1 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            if(len <= 1){
                read_input_line(buffer, size, prompt);
                return;
            }
            clear_input();
        }
    }
}

static void clear_input()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

extern void handle_delete_one(struct Address **list)
{
    int pos = -1;
    printf("\nType in the position of the address you want to delete:\n");
    if (scanf("%i", &pos) != 1){
        handle_incorrect_input();
        return;
    }
    
    enum Return_code rc = delete_address_by_position(list, pos);
    if (rc == OUT_OF_BOUNDS){
        printf("Tried to delete out of bounds\n");
    }
} 

extern void handle_find_by_pos(struct Address *list)
{
    int pos = -1;
    printf("\nType in the position of the address you want to find:\n");
    if (scanf("%i", &pos) != 1){
        handle_incorrect_input();
        return;
    }
    const struct Address *address = find_address_by_position(list, pos);
    if (address != NULL){
        printf("\nFound address:\n");
        print_single_address(address);
    }
    else{
        printf("\nCouldn't find address at specified position\n");
    }

} 

extern void handle_find_by_property(struct Address *list)
{
    enum Find_by option = 0;
    unsigned int tmp = 0;
    char search_term[50];
    struct Address **found = NULL;

    printf("\nType in the index of the property you would like to search by:\n");
    print_property_options();
    if (scanf("%u", &tmp) != 1){
        handle_incorrect_input();
        return;
    }
    option = tmp;
    printf("\nType in the full search term:\n");
    clear_input();
    fgets(search_term, sizeof(search_term), stdin);
    search_term[strlen(search_term) - 1] = '\0';

    found = find_addresses_by_property(list, option, search_term);
    if(found != NULL){
        printf("\nFound addresses:\n");
        print_list(*found);
        delete_list(found);
        free(found);
    }
    else{
        printf("Found no matching results\n");
    }
}

static void print_property_options()
{
    printf("1: Name\n");
    printf("2: Surname\n");
    printf("3: Email\n");
    printf("4: Phone number\n");
}

extern void handle_incorrect_input()
{
    printf("\nIncorrect input\n");
    clear_input();
}