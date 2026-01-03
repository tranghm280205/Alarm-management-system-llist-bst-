#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"
#include "tree.h"
#include "models.h"

Node* alarmList = NULL;     // Linked List
TreeNode* alarmTree = NULL; // BST

//Hàm nhập 1 alarm
Alarm inputAlarm() {
    Alarm a;
    printf("Please Insert ID: ");
    scanf("%d", &a.id);
    getchar();

    printf("Please Insert TAG: ");
    fgets(a.tag, TAG_LEN, stdin);

    printf("Please Insert Time:\n");
    printf("Hour (0-23): ");
    scanf("%d", &a.time.tm_hour);
    printf("Minute (0-59): ");
    scanf("%d", &a.time.tm_min);
    printf("Second (0-59): ");
    scanf("%d", &a.time.tm_sec);

    printf("Day (1-31): ");
    scanf("%d", &a.time.tm_mday);
    printf("Month (1-12): ");
    scanf("%d", &a.time.tm_mon);
    printf("Year (+1900): ");
    scanf("%d", &a.time.tm_year);

    printf("Please Insert Priority (1=High 2=Med 3=Low): ");
    scanf("%d", &a.priority);
    getchar();

    printf("Please Insert Description: ");
    fgets(a.description, DESC_LEN, stdin);

    return a;
}

/*========================
  Xây cây BST từ Linked list
========================*/
void rebuildTree() {
    freeTree(alarmTree);
    alarmTree = NULL;

    for (Node* p = alarmList; p != NULL; p = p->next)
        alarmTree = insertBST(alarmTree, p->data);
}
//đọc file
void readFromCSV(const char* filename){
    FILE *f = fopen(filename, "r");
    if(!f){
        printf("Cannot open file!\n");
        return;
    }

    char line[512];
    fgets(line,sizeof(line),f);   // bỏ dòng tiêu đề

    while(fgets(line,sizeof(line),f)){
        Alarm a;
        char tag[TAG_LEN];
        char desc[DESC_LEN];

        sscanf(line,"%d,%49[^,],%d,%d,%d,%d,%d,%d,%d,%99[^\n]",
            &a.id,
            tag,
            &a.time.tm_year+1900,
            &a.time.tm_mon,
            &a.time.tm_mday,
            &a.time.tm_hour,
            &a.time.tm_min,
            &a.time.tm_sec,
            &a.priority,
            desc
        );

        strcpy(a.tag, tag);
        strcpy(a.description, desc);

        a.time.tm_year -= 1900;
        a.time.tm_mon  -= 1;

        if(existsId(alarmList,a.id)){
            printf("!! Duplicate ID %d -> ignored\n",a.id);
            continue;
        }

        pushBack(&alarmList,a);
    }

    fclose(f);
    rebuildTree();
    printf("==> Load complete.\n");
}

//save file
void saveToCSV(Node* head, const char* filename){
    FILE *f = fopen(filename, "w");
    if(!f){
        printf("Cannot open file!\n");
        return;
    }

    fprintf(f,"id,tag,year,month,day,hour,minute,second,priority,description\n");

    while(head){
        fprintf(f,"%d,%s,%d,%d,%d,%d,%d,%d,%d,%s",
            head->data.id,
            head->data.tag,
            head->data.time.tm_year+1900,
            head->data.time.tm_mon+1,
            head->data.time.tm_mday,
            head->data.time.tm_hour,
            head->data.time.tm_min,
            head->data.time.tm_sec,
            head->data.priority,
            head->data.description
        );
        head = head->next;
    }

    fclose(f);
    printf("==> Saved to file successfully.\n");
}

/*========================
  Menu
========================*/
void showMenu() {
    printf("\n======= ALARM MANAGEMENT SYSTEM =======\n");
    printf("1. Insert Record\n");
    printf("2. Show All Record \n");
    printf("3. Search Record by ID\n");
    printf("4. Search Record by TAG\n");
    printf("5. Delete Record by ID\n");
    printf("6. Sort Record by Priority\n");
    printf("7. Sort Record by Time\n");
    printf("8.Sort Record by ID (BST inorder)\n");
    printf("9. Load Record From CSV File\n");
    printf("10. Save Record To CSV File\n");

    printf("0. Exit\n");
    printf("Enter Your Choice: ");
}

int main() {
    int choice;
    while (1) {
        showMenu();
        scanf("%d", &choice);
        getchar();

        if (choice == 0) break;

        switch (choice) {
            case 1: {
                Alarm a = inputAlarm();
                if (existsId(alarmList, a.id)) {
                    printf("!! Duplicate ID %d. Insert rejected.\n", a.id);
                    break;
                }

                pushBack(&alarmList, a);
                rebuildTree();
                printf("==> New Node Inserted Successfully.....\n");
                break;
            }

            case 2:
                printf("\n===== LIST OF ALARMS =====\n");
                printList(alarmList);
                break;

            case 3: {
                int id;
                printf("Please Insert ID: ");
                scanf("%d", &id);
                getchar(); 

                TreeNode* result = searchBST(alarmTree, id);
                if (result){
                    printf("\n==> Alarm Found:\n");
                    printAlarm(result->data);
                }
                
                else printf("==> Not Found!\n");
                break;
            }

            case 4: {
                char tag[TAG_LEN];
                printf("Please Insert TAG: ");
                fgets(tag, TAG_LEN, stdin);
                findByTag(alarmList, tag);
                break;
            }


        // case 4: {
        //     char tag[TAG_LEN];
        //     printf("Please Insert TAG: ");
        //     scanf("%d", &tag);

        //     TreeNode* result = searchBST(alarmTree, tag);
        //     if (result)
        //         printf("==> Result: %d\n", result->data.tag);
        //     else
        //         printf("==> Not Found!\n");
        //     break;
        //}

            case 5: {
                int id;
                printf("Please Insert ID: ");
                scanf("%d", &id);
                getchar(); 

                if (deleteById(&alarmList, id)) {
                    rebuildTree();
                    printf("==> Node Deleted Successfully.....\n");
                } 
                else printf("==> Not Found!\n");
                break;
            }

        // case 6:
        //     printf("\nInorder BST: ");
        //     inorderPrint(alarmTree);
        //     printf("\n");
        //     break;
            case 6: {
                Alarm arr[200];
                int n = listToArray(alarmList, arr, 100);
                sortByPriority(arr, n);
                printf("\n===== SORT BY PRIORITY =====\n");
                printArray(arr, n);
                break;
            }
        
            case 7: {
                Alarm arr[100];
                int n = listToArray(alarmList, arr, 100);
                sortByTime(arr, n);
                printf("\n===== SORT BY TIME =====\n");
                printArray(arr, n);
                break;
            }
            case 8: { 
                printf("\n===== ALARMS SORTED BY ID (BST inorder) =====\n");
                inorderPrint(alarmTree);
                break;
            }
            case 9: {
                char filename[100];
                printf("Enter filename: ");
                fflush(stdin);
                fgets(filename,100,stdin);
                filename[strcspn(filename,"\n")] = 0;
                readFromCSV(filename);
                break;
            }

            case 10:{
                saveToCSV(alarmList,"alarms.csv");
                break;
            }
            default:
                printf("Invalid!\n");
        }
    }

    freeList(&alarmList);
    freeTree(alarmTree);

    printf("Closing.....\n");
    return 0;
}
