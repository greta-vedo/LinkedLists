#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Transaction{
    char type[10];
    int id;
    float ammount;
    struct Transaction *next;
}Transaction;

typedef struct {
    Transaction *first;
    Transaction *last;
    int size;
}List;

bool is_empty(List *list){
    return (list->size == 0);
};

Transaction *FindbyId(int id_searched, List **list){
    if (list == NULL || *list == NULL) {
        printf("Error: list pointer is NULL\n");
        return NULL;
    }
    if((*list)->size == 0){
        printf("The list is empty\n");
        return NULL;
    }

    Transaction *prev = (*list)->first;

    while(prev != NULL){
        if(prev->id == id_searched){
            printf("id found\n");
            return prev;
            break;
        }
        prev = prev->next;
    }
    printf("Id not found !\n");
    return NULL;
}

void addTransaction(char type[10], int id, float ammount, Transaction *head, List **list){
    Transaction *newTransaction = malloc(sizeof(Transaction));
    newTransaction->ammount = ammount;
    newTransaction->id = id;
    strcpy(newTransaction->type, type);

    if((*list) == NULL){
        printf("Error in the list pointer\n");
        free(newTransaction);
    }

    if(is_empty(*list)){
        newTransaction->next = NULL;
        (*list)->first = newTransaction;
        (*list)->last = newTransaction;
        (*list)->size = 1;
        printf("Empty list\n");
        return;
    }
    else{
        newTransaction->next = head->next;
        head->next = newTransaction;
        (*list)->size += 1;
    }
    if(head->next == NULL){
        (*list)->last = newTransaction;
    }
    printf("New Transaction added succesfully\n");
    return;
}

void removeTransaction(int id, List **list){
    Transaction *temp = FindbyId(id, list);
    Transaction *actual = (*list)->first;

    if(temp == NULL){
        printf("The id was not found");
        return;
    }
    //If we are removing the only element left in the list
    if((*list)->size == 1){
        (*list)->first = NULL;
        (*list)->last = NULL;
        (*list)->size--;
        printf("You removed that last element. Now the list is empty !\n");
        return;
    }
    //if we are removing the first element
    if(actual == temp){
        (*list)->first = actual->next;
        (*list)->size--;
        if((*list)->size == 1){
            (*list)->last = actual->next;
        }
        printf("Transaction removed succesfully !\n");
        free(temp); //here i free only on of the two since htey are the same memory, otherwise my code crashes
        return;
    }
    while(actual != NULL){
        if(actual->next == temp){
            actual->next =  temp->next;
            printf("while entered\n");
            //if we are removing the last element
            if(actual->next == NULL){
                (*list)->last = actual;
                if((*list)->size == 2){
                    (*list)->first = actual;
                }
            }
            (*list)->size -= 1;
            printf("The size of the list is now %d\n", (*list)->size);
            printf("Transaction removed succesfully !\n");
            free(temp);
            break;
        }
        actual = actual->next;
    }
}

void printTransactions(List **list){
    Transaction *TransactionToPrint = (*list)->first;
    if((*list)->first == NULL){
        printf("List is empty\n");
    }
    while(TransactionToPrint != NULL){
        printf("Transaction: %d, %s, %.2f\n", TransactionToPrint->id, TransactionToPrint->type, TransactionToPrint->ammount);
        TransactionToPrint = TransactionToPrint->next;
    }
}

List *create_list(){
    List *list = malloc(sizeof(List));
    list->first = NULL;
    list->last = NULL;
    list->size = 0;
};

int main(){
    int choice = 0; 
    char newType[10];
    int newId;
    float newAmmount;
    Transaction *head;
    int id_ToSearch;
    List *list;

    list = create_list(); // returns a pointer

    while(choice != 4){
        printf("What do you want to do with your list?\n1-Add Transaction\n2-Print all the transactions\n3-Remove a Transaction\n4-End the program\n");
        scanf("%d", &choice);

        switch(choice){

            case 1: getchar();
                    printf("Size of the list: %d\n", list->size);
                    printf("Insert the type of transaction to do: \n");
                    fgets(newType, sizeof(newType), stdin);

                    newType[strcspn(newType, "\n")] = 0;
                    printf("Insert the id of this Transaction: \n");
                    scanf("%d", &newId);

                    getchar();
                    printf("Insert the ammount for this transaction: \n");
                    scanf("%f", &newAmmount);

                    getchar();
                    if(is_empty(list)){
                        addTransaction(newType, newId, newAmmount, head, &list);
                    }
                    else{
                        printf("Now insert the id of the transaction after which, you want to add this new one.\n");
                        scanf("%d", &id_ToSearch);
                        getchar();
                        head = FindbyId(id_ToSearch, &list);
                        if(head != NULL){
                            addTransaction(newType, newId, newAmmount, head, &list);
                        }
                    }
                    break;

            case 2: printTransactions(&list);
                    break;
            case 3: printf("Insert the id of the transaction that you want to remove: \n");
                    scanf("%d",&id_ToSearch);
                    getchar();
                    removeTransaction(id_ToSearch, &list);
                    
                    break;

            case 4: free(list);
                    break;
            default : free(list);
                      break;
        }

    }

    return 0;
}