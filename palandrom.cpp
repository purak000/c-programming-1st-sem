#include<stdio.h>
#include<string.h>

int main(){
	char str[30];
	int a, length,flag=0;
	
	printf("\n ENTER STRING ");
	scanf("%s",str);
	
	length = strlen(str);
	
	for( int i=0; i<length/2; i++){
		if(str[i] != str[length - i - 1]){
			flag =1;
			break;
		}
	}
	if(flag==0){
		printf("Is a palandrom");
	}else{
		printf("Is not a palandrom");
	}
	
	return 0;
}
