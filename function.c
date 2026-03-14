#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "function.h"


char kname[2][10] = {"A+~F", "P/F"};

/*
 * 함수명: loadData
 * 기능: 프로그램 시작 시 'classes.txt' 파일에서 과목 데이터를 불러옴.
 * 상세: 파일에서 과목 코드, 이름, 학점, 성적 평가 방식을 읽어와 동적 할당된 구조체 배열 c에 저장.
 * 반환값: 정상적으로 읽어온 총 과목의 개수
 */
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

/*
 * 함수명: printAllClasses
 * 기능: 현재 시스템에 등록된 전체 과목 목록을 화면에 출력.
 * 상세: 구조체 배열 c에 저장된 모든 과목의 코드, 이름, 학점, 평가 방식을 지정된 형식으로 출력.
 */
void printAllClasses(struct st_class* c[], int csize){
    for(int i=0; i<csize; i++){
        printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
    }
}

/*
 * 함수명: saveAllClasses
 * 기능: 프로그램에서 추가되거나 수정된 전체 과목 데이터를 'classes.txt' 파일에 덮어써서 저장.
 * 상세: 구조체 배열 c의 내용을 파일에 기록.
 */
void saveAllClasses(struct st_class* c[], int csize){
    FILE* file;
    file = fopen("classes.txt", "w");
    for(int i=0; i<csize; i++){
        fprintf(file, "%d %s %d %d\n",c[i]->code, c[i]->name, c[i]->unit, c[i]->grading);
    }
    fclose(file);   
}

/*
 * 함수명: findClasses
 * 기능: 과목 이름으로 특정 과목을 검색.
 * 상세: 입력받은 키워드(name)가 과목 이름에 포함되어 있는지 strstr 함수로 검사하고, 일치하는 과목 정보와 총 검색된 과목 수를 출력.
 */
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


/*
 * 함수명: addNewClass
 * 기능: 새로운 과목을 시스템에 등록.
 * 상세: 입력한 과목 코드가 기존 배열 c에 이미 존재하는지 중복 검사 수행. 
 * 중복되지 않는 경우 과목명, 학점, 평가 방식을 마저 입력받아 배열의 끝에 추가.
 * 반환값: 추가된 과목을 포함한 새로운 총 과목 수 (csize + 1)
 */
int addNewClass(struct st_class* c[], int csize){
    struct st_class* p = (struct st_class*)malloc(sizeof(struct st_class));
    int flag = 0;
    
    while(1) {
        printf(">> code number > ");
        scanf("%d", &(p->code));

        // 기존에 등록된 과목 코드와 중복되는지 검사
        for(int i = 0; i < csize; i++) {
            if(c[i]->code == p->code) {
                flag = 1;
            }
        }

        // 중복 여부에 따른 예외 처리
        if(flag == 1){
            printf("Code duplicated! Retry.\n");
            flag = 0; // 다음 입력을 위해 flag 초기화
        }
        else {
            flag = 0;
            break; // 중복이 아닐 경우 루프 탈출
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

/*
 * 함수명: editClass
 * 기능: 기존에 등록된 특정 과목의 정보를 수정.
 * 상세: 수정할 과목 코드를 입력받아 존재하는지 확인. 
 * 과목을 찾으면 현재 정보를 출력해 준 뒤, 새로운 과목명, 학점, 평가 방식을 입력받아 갱신.
 */
void editClass(struct st_class* c[], int csize){
    struct st_class* p;
    int code;
    int flag = 0;
    int find = 0;
    
    while(1) {
        
        printf(">> Enter a code of class > ");
        scanf("%d", &code);

        // 기존에 등록된 과목 코드중에 입력된 코드와 같은 코드가 있는지 검사
        for(int i = 0; i < csize; i++) {
            if(c[i]->code == code) {
                flag = 1; 
                find = i; // 있을 경우 과목코드의 인덱스 번호 저장
            }
        }

        // 같은 코드가 없을 경우 flag 변수 초기화 후 재실행
        if(flag == 0){
            printf("No such class.\n");
            flag = 0;
        }
        // 같은 코드가 있을 경우 flag 변수 초기화 후 종료
        else {
            flag = 0;
            break;
        }
    }
    
    // 방금 찾은 과목코드 인덱스 번호를 가져와서 출력
    printf("> Current: [%d] %s [credits %d - %s]\n",c[find]->code, c[find]->name, c[find]->unit, kname[c[find]->grading-1]);
    printf("> Enter new class name > ");
    scanf("%s", c[find]->name);
    printf("> Enter new credits > ");
    scanf("%d", &(c[find]->unit));
    printf("> Enter new grading(1:Grade, 2: P/F) > ");
    scanf("%d", &(c[find]->grading));

    printf("> Modified.\n");

}

/*
 * 함수명: applyMyClasses
 * 기능: 사용자가 원하는 과목을 자신의 수강 신청 목록(my 배열)에 추가.
 * 상세: 입력받은 과목 코드가 전체 목록(c)에 있는지, 내 목록(my)에 중복되는지 예외 처리. 
 * 조건이 맞으면 내 목록에 추가하고, 반복해서 추가할지 여부를 질문.
 * 반환값: 업데이트된 내 수강 과목 수 (msize)
 */
int applyMyClasses(int my[], int msize, struct st_class* c[], int csize){

    struct st_class* p;

    int flag = 0;
    int find = 0;
    int code = 0;
    int addmore = 0;

    // 과목을 추가로 등록하는 과정을 반복하기 위한 반복문
    while(1) {
        
        printf(">> Enter a class code > ");
        scanf("%d", &code);

        // 과목 코드가 존재하는지 검사
        // 전체 교과목 목록 c[] 를 순회하며 입력한 코드가 있는지 확인
        for(int i = 0; i < csize; i++) {
            if(c[i]->code == code) {
                flag = 1; // 존재할 경우 flag 변수를 1로 설정
                find = i; // 해당 과목의 인덱스를 find 에 저장
            }
        }

        // 과목 코드가 중복되는지 검사
        // 내 수강과목 배열인 my[] 를 순회하며 이미 apply 한 과목인지 확인
        for(int i = 0; i < msize; i++){
            if(my[i] == code) {
                flag = 2; // 중복일 경우 예외 처리를 위해 flag 변수를 2로 설정
            }
        }

        // 검사 결과 flag 의 값에 따른 분기 처리
        if(flag == 0){
            printf("No such code of class.\n"); // 존재하지 않는 과목코드일경우
        }
        else if(flag == 2) {
            printf("Duplicate code.\n"); // 이미 apply 해서 중복되는 과목일경우
            flag = 0; // 다음 입력을 위해 초기화
        }
        else { // flag 가 1 인경우 -> 코드가 존재 & 중복 아닌 경우 = 정상 등록 처리
            printf("> [%d] %s [credits %d - %s]\n",c[find]->code, c[find]->name, c[find]->unit, kname[c[find]->grading-1]);
            // 내 수강과목 배열에 추가하고 msize 과목 개수 증가
            my[msize++] = code;
            flag = 0;

            // 추가 등록 여부 확인
            printf(">> Add more?(1:Yes 2:No) > ");
            scanf("%d",&addmore);

            // 2(No) 입력시 루프 탈출
            if(addmore == 2) {
                break;
            }
            else {
                addmore = 0;
            }
        }
    }
    
    // 최종적으로 추가된 내 수강과목의 총 개수 리턴
    return msize;
}

/*
 * 함수명: printMyClasses
 * 기능: 사용자가 신청한 수강 과목 목록과 총 신청 학점을 화면에 출력.
 * 상세: 내 수강 목록(my)에 있는 과목 코드를 전체 과목 배열(c)에서 찾아 정보를 출력하고, 
 * 각 과목의 학점을 누적하여 합산한 뒤 마지막에 총 학점을 출력.
 */
void printMyClasses(int my[], int msize, struct st_class* c[], int csize){
    
    // 총 신청 학점을 누적할 변수 초기화
    int total_credit = 0; 
 
    // 내 수강 과목 배열(my)에 있는 등록된 과목 개수(msize) 만큼 반복
    for(int i = 0; i < msize; i++) {

        // 전체 교과목 목록(c) 를 순회하며 내 수강 과목 코드와 일치하는 과목 탐색
        for(int j = 0; j < csize; j++){

            // 일치하는 과목을 찾은 경우 과목 정보 출력 & 해당 과목의 학점을 총 학점 변수에 누적합
            if(my[i] == c[j]->code) {
                printf("%d. [%d] %s [credits %d - %s]\n", i + 1, c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);
                total_credit += c[j]->unit;
            }
        }
    }

    // 최종적으로 누적된 총 신청 학점 출력
    printf("All : %d credits\n", total_credit);

}

/*
 * 함수명: saveMyClass
 * 기능: 사용자의 수강 신청 내역과 통계를 개인 텍스트 파일('my_classes.txt')로 저장.
 * 상세: 내 수강 과목 정보를 파일에 기록하고, 동시에 총 학점, P/F 과목 수, A+~F 과목 수를 각각 계산. 
 * 마지막 줄에 총 신청 과목 수, 총 학점, 그리고 평가 방식별 통계를 파일에 기록.
 */
void saveMyClass(int my[], int msize, struct st_class* c[], int csize){

    // 파일 저장을 위한 파일 포인터 선언 및 쓰기 모드 ("w") 로 파일 열기
    FILE* file;
    file = fopen("my_classes.txt", "w");

    // 총 학점 및 평가 방식별 통계를 누적할 변수 초기화
    int total_credit = 0; 
    int total_gradeclass = 0;
    int total_pfclass = 0;

    // 파일의 첫 줄에 제목 작성
    fprintf(file, "My Classes\n");

    // 내 수강 과목 배열(my)를 순회
    for(int i = 0; i < msize; i++) {

        // 전체 교과목 목록(c) 에서 일치하는 과목 코드 탐색
        for(int j = 0; j < csize; j++){
            if(my[i] == c[j]->code) {
                // 일치하는 과목의 상세 정보를 파일에 기록
                fprintf(file, "%d. [%d] %s [credits %d - %s]\n", i + 1, c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);
                total_credit += c[j]->unit; // 총 학점 누적 합산

                // strcmp 함수를 사용하여 "P/F" 문자열과 비교 후 종류에 따라 누적
                if(strcmp(kname[c[j]->grading-1] ,"P/F")) {
                    total_pfclass++;
                }
                else {
                    total_gradeclass++;
                }
            }
        }
    }

    // 파일의 마지막 줄에 총 신청 과목 수, 총 학점, 평가 방식별 통계 기록
    fprintf(file, "All : %d classes, %d credits (A+~F %d credits, P/F %d credits) ",msize, total_credit, total_pfclass, total_gradeclass);

    // 파일 쓰기 완료 후 닫기
    fclose(file);
}