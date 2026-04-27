#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include "user_interface.h"

void map_signal_handling();
void sig_handler(int signum);
void handle_option(enum action next_action, struct Address **list);

int exit_flag = 0;

int main(){
    map_signal_handling();
    const char* file_name = "/addresses.csv";
    FILE *fptr = NULL;
    struct Address *list = NULL;

    fptr = fopen(strcat(getenv("HOME"), file_name), "r");

    if (fptr != NULL){
        load_addresses(fptr, &list, ",");
        fclose(fptr);
    }

    while(exit_flag != 1){
        enum action next_action = get_next_action(&list);
        handle_option(next_action, &list);
        sleep(2);
    }
        
    delete_list(&list);
    free(list);
    
    return 0;
}

void handle_option(enum action next_action, struct Address **list)
{   
    switch(next_action){
        case DISPLAY_ALL:
            print_list(*list);
            break;
        case ADD_TO_END:
            handle_add_to_end(list);
            break;
        case INSERT:
            handle_insert(list);
            break;
        case DELETE_ALL:
            delete_list(list);
            break;
        case DELETE_ONE:
            handle_delete_one(list);
            break;
        case FIND_BY_POS:
            handle_find_by_pos(*list);
            break;
        case FIND_BY_PROPERTY:
            handle_find_by_property(*list);
            break;
        case EXIT:
            exit_flag = 1;
            break;
        default:
            handle_incorrect_input();
            break;
    }
}

void sig_handler(int signum){
    exit_flag = 1;
}

void map_signal_handling(){
    for (int i = 1; i < NSIG; i++) {
        if (i != SIGINT && i != SIGTERM && i != SIGKILL && i != SIGSTOP) {
            signal(i, SIG_IGN);
        }
    }
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);
    signal(SIGQUIT, sig_handler);
    signal(SIGKILL, SIG_DFL);
    signal(SIGABRT, SIG_DFL);
}