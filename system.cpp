// PRACTICE

#include<stdio.h>

int main(){
	FILE*pt;
	pt = fopen("test.txt","r");
	char str[100];
	if(pt == NULL){
		printf("no data");
		return 1;
	}
	
	while(fgets(str,100,pt)){
		printf("%s",str);
	
	}
	fclose(pt);
	return 0;
}
