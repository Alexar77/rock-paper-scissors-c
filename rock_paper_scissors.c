// Άρατος Αλέξανδρος
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int board(int stage,char name[],char opponent_name[],char hand[],char opponent_hand[]){
    int i=0;
    printf("stage %s  %s\n",name,opponent_name);
    for (i=1;i<stage;i++){
        printf("%d     ",i);
        if(hand[i]=='R'){
            printf("Rock  ");
        }
        else if (hand[i]=='P'){
            printf("Paper  ");
        }
        else {
            printf("Scissor  ");
        }
        if(opponent_hand[i]=='R'){
            printf("Rock\n");
        }
        else if (opponent_hand[i]=='P'){
            printf("Paper\n");
        }
        else {
            printf("Scissor\n");
        }
    }

    
}
int game (char name[],char opponent_name[]){
    srand(time(NULL));
    char per_choice,pc_choice,hand[100],opponent_hand[100];
    int random,pc_count=0,per_count=0,stage=0;

    while(pc_count!=10 && per_count!=10){

        stage++;

        // Εκτύπωση του τρέχοντος σκορ για τους δύο αντιπάλους με τη μορφή πίνακα
        printf("  **SCORE**\n%s wins = %d\n%s wins = %d\n\n",name,per_count,opponent_name,pc_count);

        // Εκτύπωση μηνύματος που να ενημερώνει τον χρήστη για τις διαθέσιμες επιλογές: α) Rock (R), β) Paper (P), γ) Scissors (S)
        printf("Your available options are:\na) For rock press (R)\nb) For paper press (P)\nc) For scissor press (S)\n");

        // Εισαγωγή από τον χρήστη της επιλογής του μέσω του χαρακτήρα ‘R’, ‘P’ ή ‘S’
        do { 
            if(scanf("%c",&per_choice)!=1 || per_choice!='R' && per_choice!='P' && per_choice!='S') {
                printf("Error reading the character (R) or (P) or (S), try again: ");
                while (getchar() != '\n');
            } else {
                break;
            }
        } while (1);
        while (getchar () != '\n'); //empty buffer

        // Υπολογισμός της επιλογής του υπολογιστή, η οποία πρέπει να ακολουθεί (ομοιόμορφα) τυχαία κατανομή
        random = rand()%3;
        if (random==0){
            pc_choice = 'R';
        }
        else if (random==1){
            pc_choice = 'P';
        }
        else{
            pc_choice = 'S';
        }

        // Αποθηκεύει τις επιλογές του υπολογιστή και του ατόμου για τον τελικό πίνακα
        hand[stage]= per_choice;
        opponent_hand[stage]= pc_choice;

        // Προσδιορισμός νικητή (ή όχι) σε αυτό του στάδιο του παιχνιδιού, εκτύπωση σχετικού μηνύματος στην οθόνη
        if(pc_choice == per_choice){
            printf("tie\n");
        }
        else if(pc_choice=='R' && per_choice=='S' ||pc_choice=='P' && per_choice=='R' ||pc_choice=='S' && per_choice=='P'){
            printf("%s won\n",opponent_name);
            // Ενημέρωση του σκορ
            pc_count++;
        }
        else{
            printf("%s won\n",name);
            // Ενημέρωση του σκορ
            per_count++;
        }
    }

    // Να θεωρηθεί νικητής όταν κάποιος παίχτης φτάσει στις 10 νίκες,να τελείωνει το παιχνίδι και να εκτυπώνεται το σχετικό μήνυμα
    if(pc_count>per_count){
        printf("%s reached 10 wins\n",opponent_name);
    }
    else{
        printf("%s reached 10 wins\n",name);
    }

    /* Με τη λήξη του παιχνιδιού να τυπώνεται συγκεντρωτικός πίνακας,
    όπου πέρα από το τελικό αποτέλεσμα να αποτυπώνονται και όλα τα ενδιάμεσα αποτελέσματα 
    (δηλαδή χειρομορφές χρήστη/υπολογιστή και νικητή) σε κάθε στάδιο του παιχνιδιού */
    board(stage,name,opponent_name,hand,opponent_hand);
    printf("  **SCORE**\n%s wins = %d\n%s wins = %d\n",name,per_count,opponent_name,pc_count);
}

int main (){
    char name[256],opponent_name[256];

    //Εκτύπωση μηνύματος που να καλωσορίζει τον χρήστη στην εφαρμογή/παιχνίδι
    printf("Welcome to rock paper scissor by Alex\n");

    // Εκτύπωση μηνύματος που να ζητάει από τον χρήστη το όνομά του )
    printf("Give me your name: ");

    //Εισαγωγή από τον χρήστη του ονόματός του μέσω πληκτρολογίου
    scanf("%s",name);
    while (getchar () != '\n'); // empty buffer

    //Εκτύπωση μηνύματος που να ζητάει από τον χρήστη το επιθυμητό όνομα του αντιπάλου-υπολογιστή
    printf("Give me the name of the opponent computer: ");

    // Εισαγωγή από τον χρήστη του επιθυμητού ονόματος του αντιπάλου-υπολογιστή
    scanf("%s",opponent_name);
    while (getchar () != '\n'); // empty buffer

    // Το παιχνίδι
    game(name,opponent_name);

    printf("Thanks for playing!!!\nEnd of the program.");
    return 0;
}