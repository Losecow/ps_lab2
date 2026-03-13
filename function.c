#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "function.h"


char kname[2][10] = {"A+~F", "P/F"};

int loadData(struct st_class* c[]){
	int count=0;
	FILE* file;

	file=fopen("classes.txt", "r");
	while(!feof(file)){
		c[count] = (struct st_class*)malloc(sizeof(struct st_class));
		int r = fscanf(file, "%d %s %d %d", &(c[count]->code),c[count]->name, &(c[count]->unit), &(c[count]->grading));
		if(r < 4) break;
		count++;
	}
	fclose(file);
	return count;
}

void printAllClasses(struct st_class* c[], int csize){
	for(int i=0; i<csize; i++){
		printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
	}
}

void saveAllClasses(struct st_class* c[], int csize){
	FILE* file;
	file = fopen("classes.txt", "w");
	for(int i=0; i<csize; i++){
		fprintf(file, "%d %s %d %d\n",c[i]->code, c[i]->name, c[i]->unit, c[i]->grading);
	}
	fclose(file);	
}

void findClasses(char* name, struct st_class* c[], int csize){
	int count = 0;

	printf("Searching (keyword : %s)\n", name);
	for(int i=0; i<csize; i++){
		if(strstr(c[i]->name, name)){
			printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
			count++;
		}
	}
	printf("%d classes found.\n", count);
}

// You must complete these functions.
int addNewClass(struct st_class* c[], int csize){
// Caution : Don't allow the duplicate class code.
// You must complete this function.

	struct st_class* p = (struct st_class*)malloc(sizeof(struct st_class));
    int flag = 0;
    
    while(1) {

        printf(">> code number > ");
        scanf("%d", &(p->code));

        for(int i = 0; i < csize; i++) {
            if(c[i]->code == p->code) {
                flag = 1;
            }
        }

        if(flag == 1){
            printf("Code duplicated! Retry.\n");
            flag = 0;
        }
        else {
            flag = 0;
            break;
        }
    }

	printf(">> class name > ");
	scanf("%s", p->name);
	printf(">> credits > ");
	scanf("%d", &(p->unit));
	printf(">> grading (1: A+~F, 2: P/F) > ");
	scanf("%d", &(p->grading));

	c[csize] = p;
	return csize+1;
}

void editClass(struct st_class* c[], int csize){
	struct st_class* p;
	int code;
    int flag = 0;
    int find = 0;
    
	while(1) {
        
        printf(">> Enter a code of class > ");
        scanf("%d", &code);

        for(int i = 0; i < csize; i++) {
            if(c[i]->code == code) {
                flag = 1;
                find = i;
            }
        }

        if(flag == 0){
            printf("No such class.\n");
            flag = 0;
        }
        else {
            flag = 0;
            break;
        }
    }
	// You must complete this section.

	
	printf("> Current: [%d] %s [credits %d - %s]\n",c[find]->code, c[find]->name, c[find]->unit, kname[c[find]->grading-1]);
	printf("> Enter new class name > ");
	scanf("%s", c[find]->name);
	printf("> Enter new credits > ");
	scanf("%d", &(c[find]->unit));
	printf("> Enter new grading(1:Grade, 2: P/F) > ");
	scanf("%d", &(c[find]->grading));

	printf("> Modified.\n");

}


// You must make all these functions.

int applyMyClasses(int my[], int msize, struct st_class* c[], int csize){

    struct st_class* p;

    int flag = 0;
    int find = 0;
    int code = 0;
    int addmore = 0;

	while(1) {
        
        printf(">> Enter a class code > ");
        scanf("%d", &code);

        for(int i = 0; i < csize; i++) {
            if(c[i]->code == code) {
                flag = 1;
                find = i;
            }
        }

        for(int i = 0; i < msize; i++){
            if(my[i] == code) {
                flag = 2;
            }
        }

        if(flag == 0){
            printf("No such code of class.\n");
        }
        else if(flag == 2) {
            printf("Duplicate code.\n");
            flag = 0;
        }
        else {
            printf("> [%d] %s [credits %d - %s]\n",c[find]->code, c[find]->name, c[find]->unit, kname[c[find]->grading-1]);
            my[msize++] = code;
            flag = 0;

            printf(">> Add more?(1:Yes 2:No) > ");
            scanf("%d",&addmore);
            if(addmore == 2) {
                break;
            }
            else {
                addmore = 0;
            }
        }
    }
    
	
	return msize;
}

void printMyClasses(int my[], int msize, struct st_class* c[], int csize){
    
    int total_credit = 0; 

    for(int i = 0; i < msize; i++) {

        for(int j = 0; j < csize; j++){
            if(my[i] == c[j]->code) {
                printf("%d. [%d] %s [credits %d - %s]\n", i + 1, c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);
                total_credit += c[j]->unit;
            }
        }
    }

    printf("All : %d credits\n", total_credit);

}

void saveMyClass(int my[], int msize, struct st_class* c[], int csize){

    FILE* file;
	file = fopen("my_classes.txt", "w");

    int total_credit = 0; 
    int total_gradeclass = 0;
    int total_pfclass = 0;

    fprintf(file, "My Classes\n");

    for(int i = 0; i < msize; i++) {

        for(int j = 0; j < csize; j++){
            if(my[i] == c[j]->code) {
                fprintf(file, "%d. [%d] %s [credits %d - %s]\n", i + 1, c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);
                total_credit += c[j]->unit;
                if(strcmp(kname[c[j]->grading-1] ,"P/F")) {
                    total_pfclass++;
                }
                else {
                    total_gradeclass++;
                }
            }
        }
    }

    fprintf(file, "All : %d classes, %d credits (A+~F %d credits, P/F %d credits) ",msize, total_credit, total_pfclass, total_gradeclass);

	fclose(file);
}
