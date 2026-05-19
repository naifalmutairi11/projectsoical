#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Node 
{
    char username[50];
    struct Node* next;
}; 

struct user {
    int id;
    char username[50];
    struct Node* following;
    struct Node* follwoers;
};


void new_Node(struct Node** head,char username[]){

struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

strcpy(newNode->username, username);

newNode->next = *head;
*head = newNode;
}

void deletNode(struct Node** head, char username[]){
    struct Node* temp = *head;
    struct Node* prev = NULL;

    while (temp != NULL){

        printf("- %s\n", temp->username);
        temp = temp->next;
        if(strcmp(temp->username, username) == 0) {

            if (prev == NULL)
            *head = temp->next;
            else
            prev->next = temp->next;

         free(temp);
         return;   
        }
        prev =temp;
        temp = temp->next;

    }
}


void follow(struct user* user1,struct user* user2){

    new_Node(&user1->following, user2->username );
    new_Node(&user2->follwoers, user1->username);

    printf("\n%s follow %ss\n", user1->username, user2->username);

}
void unfollow(struct user* user1, struct user* user2){

    deletNode(&user1->following, user2->username);

    deletNode(&user2->follwoers, user1->username);

    printf("\n%s unfollowed %s\n",
           user1->username,
           user2->username);
}

void view_following(struct user* user){

    struct Node* temp = user->following;

    printf("\n %s Following:\n", user->username);

    while (temp != NULL){

    printf("- %s\n", temp->username);

    temp = temp->next;
    }
}

void view_follwers(struct user* user){
    struct Node* temp = user->follwoers;

    printf("\n %s Followers:\n", user->username);
}
int main(){

    struct user Naif = {
        1,"Naif",NULL, NULL
    };

    struct user Khild = {
        2,"Khild",NULL, NULL
    };

    struct user Mohammed = {
        3,"Mohammed",NULL, NULL
    };

follow(&Naif, &Mohammed);
follow(&Naif, &Khild);

view_following(&Naif);
view_follwers(&Khild);

unfollow(&Naif ,&Khild);

view_follwers(&Khild);

    return 0;
}