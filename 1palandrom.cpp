#include<stdio.h>
#include<string.h>

int main(){
	char str[10];
	int len,count=0;
	
	printf("ENTRE STRING:");
	scanf("%s",str);
	
	len=strlen(str);
	
	for(int i=0; i<10; i++){
		if(str[i]!=str[len-i-1]){
			count=1;
			break;
		}
	}	
	
	if(count=0){
		printf("Is a palindrom");
	}else{
		printf("Not a palandreom");
	}
	return 0;
}
