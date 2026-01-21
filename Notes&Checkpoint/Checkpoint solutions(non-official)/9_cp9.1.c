#include <stdio.h>

int main() {
    int seats;
    int votes;
    int lists;
    printf("%s", "Total number of seats: ");
    scanf("%d", &seats);
    printf("%s", "Total number of votes: ");
    scanf("%d", &votes);
    printf("%s", "Total number of lists: ");
    scanf("%d", &lists);
    int quota = votes/seats;
    for (int i = 1; i < lists+1; i++){
        printf("%s%d%s", "Votes for list ",i,": ");
        scanf("%d", &votes);
        int AS = votes/quota;
        int Rmd = votes - AS*quota;
        printf("%s%d%s%d%s", "Automatic seat for list ",i,": ", AS,"\n");
        printf("%s%d%s%d%s", "Remainder for list ",i,": ", Rmd,"\n");
    }
}