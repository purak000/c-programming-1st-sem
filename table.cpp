#include<stdio.h>
#include<stdlib.h>

struct Table{
	int size;
	int price;
	char color[20];
};

int main(){
	struct Table t[2];
	int choice;
	
		printf("\n ENTER DATA IN TABLE \n");
		for(int i=0; i<2; i++){
			printf("\nsize: ");
			scanf("%d",&t[i].size);
			
			printf("\nprice: ");
			scanf("%d",&t[i].price);
			
			printf("\ncolor: ");
			scanf("%s",t[i].color);
		}
	
	printf("\n ENTER CHOICE \n");
	printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
	
	printf("\n 1. PRINT ALL ARRAY OF TABLE");
	printf("\n 2.SAVE ALL RECORDS IN DATA FILE ");
	printf("\n 3.READ FROM FILE");
	printf("\n 4. ERASE ALL DATA");
	printf("\n ENTRE CHOICE:");
	scanf("%d",&choice);
	printf("\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");

	switch(choice){
	
	case 1:
			printf("\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");

		printf("ALL DATA ON TABLE\n");
			printf("\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");

		for(int i=0; i<2; i++){
			printf(" size: %d\n price: %d\n color: %s\n",t[i].size,t[i].price,t[i].color);
			printf("\n");
		}
			printf("\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");

		break;
	case 2:
		
			FILE*fp;
			fp= fopen("table.txt","a");
			
			if(fp == NULL){
			    	printf("File error\n");
		    		break;
			}
			
			fprintf(fp,"\n. DATA FROM TABLE: ");
			for(int i=0; i<2; i++){
				fprintf(fp,"DATA FROM %d no of table ",i+1);
				fprintf(fp,"\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");
	
				fprintf(fp," size: %d\n price: %d\n color: %s\n",t[i].size,t[i].price,t[i].color);
				fprintf(fp,"\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");
				}
			fclose(fp);
			printf("DATA SAVED SUCCEFULLY ");
				printf("\n>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");

		break;
	case 3:
		{
		
			FILE*fp;
			fp= fopen("table.txt","r");
			
			if(fp == NULL){
			    	printf("File error\n");
		    		break;
			}
			
			struct Table te;
			
			while(fscanf(fp,"%d %d %s",&te.size,&te.price,te.color)==3){
				printf(" size: %d\n price: %d\n color: %s\n",te.size,te.price,te.color);
				printf("\n");
			}
		fclose(fp);
			
			break;
	case 4:
			FILE *fp = fopen("table.txt", "w");
			
			if(fp == NULL){
			    printf("File error\n");
			}
			else{
			    printf("All data deleted\n");
			    fclose(fp);
			}
			
			break;
			
		}
	case 0:
		
		break;

	}
	return 0;
}
