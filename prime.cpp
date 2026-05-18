#include <stdio.h>

int main() {
    int b, prime;

    printf("ENTER THE NUMBER UP TO WHICH YOU WANT TO FIND PRIMES: ");
    scanf("%d", &b);

    for(int i = 2; i <= b; i++) {
        prime = 1;

        for(int j = 2; j <= i/2; j++) {
            if(i % j == 0) {
                prime = 0;
                break;
            }
        }

        if(prime == 1) {
            printf("%d is prime\n", i);
        } else {
            printf("%d is not a prime\n", i);
        }
    }

    return 0;
}
