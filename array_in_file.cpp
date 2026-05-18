#include<stdio.h>

int main(){
	int arr[10];
	
	printf("ENTER DATA IN ARRAY: ");
	for(int i=0; i<10; i++){
	scanf("%d",&arr[i]);	
	}
	
	FILE*pt;
	pt = fopen("arry.dat","w");
	
	fprintf(pt,"ARRAY'S DATA : \n");
	for(int i=0; i<10; i++){
		fprintf(pt,"%d",arr[i]);
		fprintf(pt,"\t");
	}
	fprintf(pt,"\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");
	fclose(pt);
	
	
	
	
	
	return 0;
}
