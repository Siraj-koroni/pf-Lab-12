#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int n,index, highestIndex = 0;
    printf("Enter the number of movie category: ");
    scanf("%d", &n);
    getchar();
    int *totalRating;
    totalRating=(int*)malloc(n*sizeof(int));
    if (totalRating==0)
    {
        printf("\nMemory allocation failed.");
        return 1;
    }
    
    int total;
    for (int i = 0; i < n; i++)
    {
       printf("\nEnter rating for %d catgory: ",i+1);
       scanf("%d",&totalRating[i]);
       total+=totalRating[i];
    }

    double avg=total/n;

    for (int i = 1; i < n; i++) {
        if (totalRating[i] > totalRating[highestIndex]) {
            highestIndex = i;
        }
    }
    
    printf("\nTotal ratings: %d", total);
    printf("\nAverage rating per category: %.2f", avg);
    printf("\nCategory with highest rating: %d (rating = %d)\n", highestIndex + 1, totalRating[highestIndex]);
    
    printf("\nEnter rataing to update: ");
    scanf("%d",&index);
    if (index<1||index>n)
    {
          printf("\nInvalid rating.Try again");
          
    }
    else{
        printf("\nEnter new rating value: ");
        scanf("%d",&totalRating[index-1]);
        printf("\nRating updated successfully ");
    }
    printf("\nUpdated list:");
    for (int i = 0; i < n; i++)
    {
       printf("\nRating %d: %d",i+1,totalRating[i]);
    }
    
    free(totalRating);
    return 0;

    }
    

