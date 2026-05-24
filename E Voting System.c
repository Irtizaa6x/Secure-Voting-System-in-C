//Name: Md Irtija Azad Talha  ID: 250002144
//Name: S.M. Fahad            ID: 250002129


//Voting System using C language

#include <stdio.h>
#include <string.h>

// ===== ADDED FOR HIDDEN INPUT(from chatgpt) =====
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
// =================================

#define MAX_VOTES 20

struct Candidate {
    char name[50];
    int votes;
};

// ===== ADDED FUNCTION (FOR PRIVACY)(from Chatgpt) =====
void getHiddenInput(char *input) {
    struct termios oldt, newt;
    int i = 0;
    char ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    while ((ch = getchar()) != '\n' && i < 9) {
        input[i++] = ch;
        printf("*");
    }
    input[i] = '\0';

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    printf("\n");
}
// ========================================

int main() {
    int n;
    char input[10];

    printf("Enter number of candidates: ");
    scanf("%d", &n);
    getchar(); // clear buffer

    struct Candidate c[n];
    for (int i = 0; i < n; i++) {
        printf("Enter candidate %d name: ", i + 1);
        fgets(c[i].name, 50, stdin);
        c[i].name[strcspn(c[i].name, "\n")] = 0;
        c[i].votes = 0;
    }

    printf("\n--- Voting Started ---\n");

    for (int voter = 1; voter <= MAX_VOTES; voter++) {
        printf("\nVoter %d, cast your vote (type candidate number or 'end' to finish):\n", voter);
        for (int i = 0; i < n; i++) {
            printf("%d. %s\n", i + 1, c[i].name);
        }

        // ===== REPLACED INPUT LINE (PRIVACY)(from Chatgpt) =====
        getHiddenInput(input);
        // ========================================

        if (strcmp(input, "end") == 0) {
            printf("Voting ended early by election authority.\n");
            break;
        }

        int vote = atoi(input);
        if (vote >= 1 && vote <= n) {
            c[vote - 1].votes++;
            printf("Vote cast successfully!\n");
        } else {
            printf("Invalid choice! Try again.\n");
            voter--; // retry the same voter
        }
    }

    printf("\n--- Voting Closed ---\n");
    printf("Vote Results:\n");
    for (int i = 0; i < n; i++) {
        printf("%s - %d votes\n", c[i].name, c[i].votes);
    }

    // Show leading candidate
    int maxIndex = 0;
    for (int i = 1; i < n; i++) {
        if (c[i].votes > c[maxIndex].votes) {
            maxIndex = i;
        }
    }
    printf("Leading Candidate: %s (%d votes)\n", c[maxIndex].name, c[maxIndex].votes);

    return 0;
}


