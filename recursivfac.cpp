#include<stdio.h>

int factorial(int n){
	if(n<=1){
		return 1;
	}
	return 	n*factorial(n-1);

}

int main(){
	int n,v;
	printf("enter the n: ");
	scanf("%d",&n);
	v=factorial(n);

	printf(" Factorial %d: %d",n,v);
	return 0;
}
