// Άρατος Αλέξανδρος
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NAME_SIZE 256

// Αδειάζει την υπόλοιπη γραμμή. Αν τελείωσε η είσοδος, τερματίζει το πρόγραμμα
void clearLine(void){
    int c;
    while ((c = getchar()) != '\n') {
        if (c == EOF) {
            printf("\nEnd of input.\n");
            exit(1);
        }
    }
}

// Διαβάζει ένα όνομα (μπορεί να έχει και κενά)
void readName(char name[]){
    while (scanf(" %255[^\n]",name)!=1) {
        clearLine();
    }
    clearLine();
}

const char* handName(char hand){
    if (hand=='R') return "Rock";
    if (hand=='P') return "Paper";
    return "Scissors";
}

// Επιστρέφει 1 αν η πρώτη επιλογή κερδίζει τη δεύτερη
int beats(char a,char b){
    return (a=='R' && b=='S') || (a=='P' && b=='R') || (a=='S' && b=='P');
}

// Τυπώνει όλους τους γύρους, από τον 1 μέχρι και τον τελευταίο
void board(int stage,char name[],char opponent_name[],char hand[],char opponent_hand[]){
    int i;
    printf("\n%-6s %-10s %-10s %s\n","round","you","computer","winner");
    for (i=1;i<=stage;i++){
        const char* winner = "tie";
        if (beats(hand[i],opponent_hand[i])) winner = name;
        else if (beats(opponent_hand[i],hand[i])) winner = opponent_name;
        printf("%-6d %-10s %-10s %s\n",i,handName(hand[i]),handName(opponent_hand[i]),winner);
    }
    printf("\n");
}

void game (char name[],char opponent_name[]){
    srand(time(NULL));
    char per_choice,pc_choice;
    char *hand=NULL,*opponent_hand=NULL;
    int capacity=0;
    int random,pc_count=0,per_count=0,stage=0;

    while(pc_count!=10 && per_count!=10){

        stage++;

        // Εκτύπωση του τρέχοντος σκορ για τους δύο αντιπάλους με τη μορφή πίνακα
        printf("  **SCORE**\n%s wins = %d\n%s wins = %d\n\n",name,per_count,opponent_name,pc_count);

        // Εκτύπωση μηνύματος που να ενημερώνει τον χρήστη για τις διαθέσιμες επιλογές: α) Rock (R), β) Paper (P), γ) Scissors (S)
        printf("Your available options are:\na) For rock press (R)\nb) For paper press (P)\nc) For scissors press (S)\n");

        // Εισαγωγή από τον χρήστη της επιλογής του μέσω του χαρακτήρα ‘R’, ‘P’ ή ‘S’
        do { 
            if(scanf("%c",&per_choice)!=1 || (per_choice!='R' && per_choice!='P' && per_choice!='S')) {
                printf("Error reading the character (R) or (P) or (S), try again: ");
                clearLine();
            } else {
                break;
            }
        } while (1);
        clearLine(); //empty buffer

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
        // Οι ισοπαλίες δεν έχουν όριο, άρα οι πίνακες μεγαλώνουν όταν γεμίσουν
        if (stage>=capacity){
            capacity = capacity==0 ? 100 : capacity*2;
            hand = realloc(hand,capacity);
            opponent_hand = realloc(opponent_hand,capacity);
            if (hand==NULL || opponent_hand==NULL){
                printf("Not enough memory\n");
                exit(1);
            }
        }
        hand[stage]= per_choice;
        opponent_hand[stage]= pc_choice;

        // Προσδιορισμός νικητή (ή όχι) σε αυτό του στάδιο του παιχνιδιού, εκτύπωση σχετικού μηνύματος στην οθόνη
        if(pc_choice == per_choice){
            printf("tie\n");
        }
        else if(beats(pc_choice,per_choice)){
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
    free(hand);
    free(opponent_hand);
}

int main (){
    char name[NAME_SIZE],opponent_name[NAME_SIZE];

    //Εκτύπωση μηνύματος που να καλωσορίζει τον χρήστη στην εφαρμογή/παιχνίδι
    printf("Welcome to rock paper scissors by Alex\n");

    // Εκτύπωση μηνύματος που να ζητάει από τον χρήστη το όνομά του )
    printf("Give me your name: ");

    //Εισαγωγή από τον χρήστη του ονόματός του μέσω πληκτρολογίου
    readName(name);

    //Εκτύπωση μηνύματος που να ζητάει από τον χρήστη το επιθυμητό όνομα του αντιπάλου-υπολογιστή
    printf("Give me the name of the opponent computer: ");

    // Εισαγωγή από τον χρήστη του επιθυμητού ονόματος του αντιπάλου-υπολογιστή
    readName(opponent_name);

    // Το παιχνίδι
    game(name,opponent_name);

    printf("Thanks for playing!!!\nEnd of the program.\n");
    return 0;
}
