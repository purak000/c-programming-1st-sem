// Online C compiler to run C program online
#include <stdio.h>
#include<math.h>
int feb(int n);
int prime( int z);
int main() {
    int n,z,v;
    
    printf("enter the number:");
    scanf("%d",&n);
    
    z=feb(n);
    v=prime(z);
    
    
    return 0;
}

int feb(int n){
    int feb=0,a=0,b=1;
    
    if(n==1){
        a;
    }else{
    for(int i=0; i<n-1; i++){
        feb=a+b;
        a=b;
        b=feb;
    }
    }
    return a;
}

int prime( int z){
    int prime=1;
    if(z<=1){
        printf("none");
    }else{
        for(int i=2; i<=sqrt(z); i++){
         if(z%i==0){
               prime=0;
           } 
        }
        if(prime!=0){
        printf("its prime ");
        }else{
         printf("is not prime ");
    }

}  
return prime;  
}


