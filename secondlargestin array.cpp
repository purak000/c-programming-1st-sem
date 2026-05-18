#include<stdio.h>

int main(){
	int arr[5]={1,2,3,4,5};
	int a;
	
	for(int i=0; i<5; i++){
		for(int j=0; j<4; j++){
			if(arr[j]>=arr[j+1]){
				a=arr[j+1];
				arr[j+1]=arr[i];
				arr[j]=a;
				
			}
			
		}
	}
	
	printf("second largest value=%d",arr[5-2]);
	
	return 0;
	
}
