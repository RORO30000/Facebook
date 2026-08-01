#include <stdio.h>
#include <stdlib.h>

double*** create3D(int m, int n, int k){
  double ***mat = malloc(m * sizeof(double**));

  for(int i = 0; i < m; i++){
    mat[i] = malloc(n * sizeof(double*));
    for(int j = 0; j < n; j++){
      mat[i][j] = malloc(k * sizeof(double));
    }
  }
  return mat;
}

void free3D(int m, int n, double ***mat){
  for(int i = 0; i < m; i++){
    for(int j = 0; j < n; j++){
      free(mat[i][j]);
    }
    free(mat[i]);
  }
  free(mat);
}

void print3D(int m, int n, int k, double ***mat){
  for(int i = 0; i < m; i++){
    printf("\nLayer %d: \n", i);
    for(int j = 0; j < n; j++){
      for(int l = 0; l < k; l++)
        printf("%6.2f ", mat[i][j][k]);
      printf("\n");
    }
  }
}

int main(){
  int m = 2;
  int n = 3;
  int k = 4;
  double ***mat = create3D(m, n, k);
  int value = 1;

  for(int i = 0; i < m; i++)
    for(int j = 0; j < n; j++)
      for(int l = 0; l < k; l++)
        mat[i][j][l] = value++;
  
  print3D(m, n, k, mat);

  free3D(m, n, mat);

  return 0;
}

