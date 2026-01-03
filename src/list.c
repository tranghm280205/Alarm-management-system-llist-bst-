#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "models.h"


//Tạo node mới
Node* createNode(Alarm a) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (n == NULL) return NULL;
    n->data = a;
    n->next = NULL;
    return n;
}

//Thêm phần tử vào cuối danh sách (~~inserttail)
void pushBack(Node** head, Alarm a) {
    Node* e = createNode(a);
    if (e == NULL) return;

    if (*head == NULL) {
        *head = e;
        return;
    } // Nếu danh sách hiện tại đang rỗng (*head == NULL), thì node mới sẽ trở thành phần tử đầu tiên. Gán *head = e và kết thúc hàm.


    Node* p = *head;
    while (p->next != NULL)
        p = p->next;

    p->next = e;
}

//kiểm tra chống trùng ID
int existsId(Node* head, int id){
    while(head){
        if(head->data.id == id)
            return 1;
        head = head->next;
    }
    return 0;
}


// Xóa phần tử theo ID (~~deleteafter)
int deleteById(Node** head, int id) {
    if (*head == NULL) return 0;

    Node* cur = *head;
    Node* prev = NULL;

    while (cur != NULL) {
        if (cur->data.id == id) {
            if (prev == NULL) {
                *head = cur->next;   // xóa node đầu
            } else {
                prev->next = cur->next;
            }
            free(cur);
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

//Tìm Alarm theo ID (~~seek)
Node* findById(Node* head, int id) {
    for (; head != NULL; head = head->next) {
        if (head->data.id == id)
            return head;
    }
    return NULL;
}

//Tìm Alarm theo Tag
void findByTag(Node* head, const char* tag){
    int found = 0;

    for(; head != NULL; head = head->next){
        if(strcmp(head->data.tag, tag) == 0){
            if(!found)
                printf("\n===== RESULT =====\n");

            printAlarm(head->data);
            printf("------------------\n");
            found = 1;
        }
    }

    if(!found)
        printf("==> Not Found!\n");
}

//In toàn bộ danh sách
void printList(Node* head) {
    if (head==NULL){
        printf("List is Empty!\n");
        return;
    }

    for (; head != NULL; head = head->next) {
        printf("ID: %d\n", head->data.id);
        printf("Device: %s", head->data.tag);
        printf("Time: %02d/%02d/%04d %02d:%02d:%02d\n", 
            head->data.time.tm_mday,
            head->data.time.tm_mon+1,
            head->data.time.tm_year+1900,
            head->data.time.tm_hour,
            head->data.time.tm_min,
            head->data.time.tm_sec);

        printf("Priority:");
        switch (head->data.priority) {
            case 1: printf("High\n"); break;
            case 2: printf("Medium\n"); break;
            case 3: printf("Low\n"); break;
            default: printf("N/A\n"); break;
        }

        printf("Description: %s\n", head->data.description);
        printf("------------------\n"); 
         /* in thêm các trường khác nếu cần */ 
    }

    // printf("----------------------------------------------------------------------------------------------\n");
    // printf("| %-5s | %-15s | %-19s | %-8s | %-25s |\n",
    //        "ID", "Tag", "Thoi gian", "Priority", "Mo ta");
    // printf("----------------------------------------------------------------------------------------------\n");
    
    // for (; head != NULL; head = head->next) {
    //     printf("| %-5d | %-15s | %02d/%02d/%04d %02d:%02d:%02d | ",
    //         head->data.id,
    //         head->data.tag,
    //         head->data.time.tm_mday,
    //         head->data.time.tm_mon+1,
    //         head->data.time.tm_year+1900,
    //         head->data.time.tm_hour,
    //         head->data.time.tm_min,
    //         head->data.time.tm_sec
    //     );
    //     //  char timeStr[20];
    //     // snprintf(timeStr, sizeof(timeStr),
    //     //          "%02d/%02d/%04d %02d:%02d:%02d",
    //     //          head->data.time.tm_mday,
    //     //          head->data.time.tm_mon + 1,
    //     //          head->data.time.tm_year + 1900,
    //     //          head->data.time.tm_hour,
    //     //          head->data.time.tm_min,
    //     //          head->data.time.tm_sec);

    //     // printf("| %-5d | %-10s | %-19s | ",
    //     //        head->data.id,
    //     //        head->data.tag,
    //     //        timeStr);

    //     // In Priority dạng chữ
    //     switch (head->data.priority) {
    //         case 1: printf("%-8s | ", "High"); break;
    //         case 2: printf("%-8s | ", "Medium"); break;
    //         case 3: printf("%-8s | ", "Low"); break;
    //         default: printf("%-8s | ", "N/A"); break;
    //     }

    //     // In mô tả
    //     printf("%-25s |\n", head->data.description);

        /* in thêm các trường khác nếu cần */
//     }

//     printf("----------------------------------------------------------------------------------------------\n");
}

//In 1 alarm trong list
void printAlarm(Alarm a){
    printf("ID: %d\n", a.id);
    printf("Device: %s", a.tag);
    printf("Time: %02d/%02d/%04d %02d:%02d:%02d\n",
        a.time.tm_mday,
        a.time.tm_mon+1,
        a.time.tm_year+1900,
        a.time.tm_hour,
        a.time.tm_min,
        a.time.tm_sec
    );
    printf("Priority: %d\n", a.priority);
    printf("Description: %s\n", a.description);
}

//Giải phóng toàn bộ danh sách (~~deleteall)
void freeList(Node** head) {
    Node* p;
    while (*head != NULL) {
        p = (*head)->next; //lưu node kế tiếp.
        free(*head);
        *head = p;
    }
}

//  Chuyển list sang mảng
int listToArray(Node* head, Alarm arr[], int maxSize) {
    int count = 0;
    for (; head != NULL && count < maxSize; head = head->next) {
        arr[count++] = head->data;
    }
    return count;
}

// In mảng
void printArray(Alarm arr[], int n){
    for(int i=0;i<n;i++){
        printAlarm(arr[i]);
        printf("-------------------\n");
    }
}

//so sánh trên mảng
//Priority
int cmpPriority(const void* x, const void* y){
    Alarm *a = (Alarm*)x;
    Alarm *b = (Alarm*)y;
    return a->priority - b->priority;   // 1 (High) < 2 (Medium) < 3 (Low)
}

void sortByPriority(Alarm arr[], int n){
    qsort(arr, n, sizeof(Alarm), cmpPriority);
}

//Time
int cmpTime(const void* x, const void* y){
    Alarm *a = (Alarm*)x;
    Alarm *b = (Alarm*)y;

    if (a->time.tm_year != b->time.tm_year)
        return a->time.tm_year - b->time.tm_year;

    if (a->time.tm_mon != b->time.tm_mon)
        return a->time.tm_mon - b->time.tm_mon;

    if (a->time.tm_mday != b->time.tm_mday)
        return a->time.tm_mday - b->time.tm_mday;

    if (a->time.tm_hour != b->time.tm_hour)
        return a->time.tm_hour - b->time.tm_hour;

    if (a->time.tm_min != b->time.tm_min)
        return a->time.tm_min - b->time.tm_min;

    return a->time.tm_sec - b->time.tm_sec;
}

void sortByTime(Alarm arr[], int n){
    qsort(arr, n, sizeof(Alarm), cmpTime);
}



