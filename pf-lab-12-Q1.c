#include<stdio.h>
#include<string.h>
#include<stdlib.h>

int main(){
    int n ,index, lowestIndex = 0;
    int *stockCount;
    printf("Enter number of book categories: ");
    scanf("%d",&n);
     stockCount=(int *)malloc(n*sizeof(int));
    if (stockCount==NULL)
    {
       printf("\nMemory allocation failed.");
       return 1;
    }
    int total;
    for (int i = 0; i < n; i++)
    {
        printf("\nEnter stock count for %d category: ",i+1);
        scanf("%d",&stockCount[i]);
        total+=stockCount[i];
    }
    double avg=total/n;

    for (int i = 1; i < n; i++) {
        if (stockCount[i] < stockCount[lowestIndex]) {
            lowestIndex = i;
        }
    }
    printf("\nTotal stock: %d", total);
    printf("\nAverage stock per category: %.2f", avg);
    printf("\nCategory with lowest stock: %d (Stock = %d)\n", lowestIndex + 1, stockCount[lowestIndex]);
    
    printf("\nEnter  category to update: ");
    scanf("%d",&index);
    if (index<1||index>n)
    {
       printf("\nInvalid category.Try again");
    }
    else{
        printf("\nEnter new stock value: ");
        scanf("%d",&stockCount[index-1]);
        printf("\nStock updated successfully ");
    }
    printf("\nUpdated list:");
    for (int i = 0; i < n; i++)
    {
       printf("\nCategory %d: %d",i+1,stockCount[i]);
    }
    
    free(stockCount);
    return 0;

}