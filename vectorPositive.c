#include <stdio.h>
#include <stdlib.h>

int* positiveElements(int *v, int n, int *newSize){
  int count = 0;

  for(int i = 0; i < n; i++){
    if(v[i] > 0)
      count++;
  }
  *newSize = count;

  int *res = malloc(count * sizeof(int));
  int j = 0;
  for(int i = 0; i < n; i++){
    if(v[i] > 0){
      res[j] = v[i];
          j++;
      }
  }
  return res;
}

int main(){

  int v[] = {-3, 5, 2, -1, 7, 0, 4};
  int n = 7;
  printf("Vector: ");
  for(int i = 0; i < n; i++)
    printf("%d ", v[i]);
  printf("\n");

  int newSize;

  int *pos = positiveElements(v, n, &newSize);

  printf("Positive elements:\n");

  for(int i = 0; i < newSize; i++){
      printf("%d ", pos[i]);
  }
  printf("\n");

  free(pos);

  return 0;
}
