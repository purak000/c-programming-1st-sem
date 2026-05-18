#include<stdio.h>
#define N 2

int main(){
	int mat[N][N],max;
	
	printf(" ENTER THE VALUE OF MATRIX 5*5 :");
	for(int i=0; i<N; i++){
		for(int j=0; j<N; j++){
			scanf("%d",&mat[i][j]);
		}
	}
	
	printf("\n");

	for(int i=0; i<N; i++){
		max=mat[i][0];
		
		for(int j=1; j<N; j++){
			if(mat[i][j]>max){
				max=mat[i][j];
			}
		}
		printf("row	%d: %d\n",i+1,max);
	}
	 
	return 0;
};
