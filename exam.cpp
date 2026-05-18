#include<stdio.h>

int main(){
	FILE*pt;
	char j[100];
	pt=fopen("exam.txt","r");
	
	if(pt==NULL){
		printf("Error opening file");
		return 1;
	}
	
	if(pt!=NULL){
		fgets(j,100,pt);
		printf("Data from file: %s",j);
		fclose(pt);
	}
	
	return 0;
}
