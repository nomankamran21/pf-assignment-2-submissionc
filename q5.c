#include <stdio.h>
#include <string.h>

void encrypt(char message[], char encod[]) {
    int choice;  
    int length = strlen(message); 
    printf("\n is someone intercepting the message (1 for yes and 0 for no): ");
    scanf("%d", &choice);

    if (choice == 0) {
        printf("\n you're good to go and your message will be sent on the given time");
    } else {
        for (int i = 0; i < length; i++) {
            encod[length - 1 - i] = message[i];
        }
        for (int i = 0; i < length; i++) {
            if (encod[i] >= 'A' && encod[i] <= 'Z') {
                encod[i] = encod[i] + 32;
            } else if (encod[i] >= 'a' && encod[i] <= 'z') {
                encod[i] = encod[i] - 32;
            }
        }
    }
    encod[length] = '\0'; 
    printf("\n the encoded message is: "); 
    for (int i = 0; i < length; i++) { 
        printf("%c", encod[i]);
    }
    return;
}

void decode(char encod[], char decoded[]) {
    int length = strlen(encod);
    
    for (int i = 0; i < length; i++) {
        if (encod[i] >= 'A' && encod[i] <= 'Z') {
            decoded[i] = encod[i] + 32; 
        } else if (encod[i] >= 'a' && encod[i] <= 'z') {
            decoded[i] = encod[i] - 32; 
        } else {
            decoded[i] = encod[i]; 
        }
    }
    
    for (int i = 0; i < length; i++) {
        decoded[i]= encod[length - 1 - i] ;
    }
    decoded[length] = '\0'; 

    printf("\n the decoded message is: "); 
    for (int i = 0; i < length; i++) { 
        printf("%c", decoded[i]);
    }
    return;
}

int main() {
    char message[50];
    char encod[50];
    char decoded[50];
    int choice;
    printf("\n please enter the message you want to send via the TCS courier service: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0'; // to remove new line from fgets

    while (1) {
        printf("\n options");
        printf("\n 1. encode");
        printf("\n 2. decode");
        printf("\n 3. exit");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                encrypt(message, encod);
                break;
            case 2:
                decode(encod, decoded);
                break;
            case 3: 
                printf("\n exiting the program");
                return 0;
            default:
                printf("\n invalid number entered");
                break;
        }
    }
}