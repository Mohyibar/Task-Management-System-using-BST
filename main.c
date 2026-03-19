//Name: Mohyeddin Eis
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ID 0
#define NAME 1
#define DATE 2
#define DURATION 3
int rootType=ID;
int PerformedPrinted=0;
////////////
struct node;
typedef struct node node;
typedef node* ptr;
typedef ptr tree;
struct node {
    int id;
    char* name;
    char* date;
    double duration;
    int isPerformed;
    ptr right;
    ptr left;
};
tree root=NULL;

void menu();
double cmp(node, node, int);
ptr Insert(node, ptr, int);
ptr Delete(node, ptr, int);
ptr FindMin(ptr);
ptr Search(node, ptr, int);
ptr SearchByRoot(node, ptr);
ptr SearchAll(node, ptr, int);
void asking(ptr, int);
int isEmpty();
int getSize(ptr, int);
int numberOfLeaves(ptr, int);
int numberOfInternals(ptr, int);
int getMaxHeight(ptr);
void RestructureBST(ptr, int);
void ViewTasks(ptr, int);

void LoadFromFile(FILE*);
void AddTask();
void DeleteTask();
void SearchForTask();
void PerformTask();
void PrintTasks(int);
void ChangeRootType();
void ViewBSTInfo();

//void printTree(ptr);

int main() {
    char fileName[] = "C:/Users/mohyi/OneDrive/Desktop/projects/Programming projects/c projects/Project 2/tasks.txt";
    int choice=-1;
    int fileExists=0;
    char c;
    printf("\n---------- Welcome to our Task Management System ----------");
    while(choice!=10) {
        menu();
        scanf("%d", &choice);
        scanf("%c", &c);
        PerformedPrinted=0;
        switch (choice) {
            case 1:
                if (!fileExists) {
                    FILE* filePointer = fopen(fileName, "r");
                    if (filePointer!=NULL) {
                        LoadFromFile(filePointer);
                        printf("The File is loaded successfully.\n");
                        fileExists=1;
                        fclose(filePointer);
                    }
                    else printf("The File doesn't exists.\n");
                }
                else printf("The File is already loaded.\n");
            break;
            case 2:
                if (fileExists) AddTask();
            break;
            case 3:
                if (fileExists) {
                    if (!isEmpty())
                        DeleteTask();
                    else printf("The Tree is Empty.\n");
                }
            break;
            case 4:
                if (fileExists) {
                    if (!isEmpty())
                        SearchForTask();
                    else printf("The Tree is Empty.\n");
                }
            break;
            case 5:
                if (fileExists) {
                    if (!isEmpty())
                        PerformTask();
                    else printf("The Tree is Empty.\n");
                }
            break;
            case 6:
                if (fileExists) {
                    if (!isEmpty()) {
                        PrintTasks(0);
                        if (!PerformedPrinted) printf("There is no Unperformed Tasks.\n");
                    }
                    else printf("The Tree is Empty.\n");
                }
            break;
            case 7:
                if (fileExists) {
                    if (!isEmpty()) {
                        PrintTasks(1);
                        if (!PerformedPrinted) printf("There is no Performed Tasks.\n");
                    }
                    else printf("The Tree is Empty.\n");
                }
            break;
            case 8:
                if (fileExists) {
                    if (!isEmpty())
                        ChangeRootType();
                    else printf("The Tree is Empty.\n");
                }
            break;
            case 9:
                if (fileExists) {
                    if (!isEmpty())
                        ViewBSTInfo();
                    else printf("The Tree is Empty.\n");
                }
            break;
            case 10:
                printf("Thanks for using our Task Management System...\n");
            break;
            default: printf("No such operation.\n");
        }
        if (!fileExists && choice>1 && choice<10) printf("The file is not loaded yet.\n");
    }
    return 0;
}
void menu() {
    printf("\nChoose one of the following options:\n");
    printf("1) Load Tasks File.\n");
    printf("2) Add a New Task.\n");
    printf("3) Delete a Task.\n");
    printf("4) Search for a Task.\n");
    printf("5) Perform a Task.\n");
    printf("6) View Unperformed Tasks.\n");
    printf("7) View Performed Tasks.\n");
    printf("8) Restructure the Tasks BST.\n");
    printf("9) View the tasks BST info.\n");
    printf("10) Exit.\n[Structure is based on ");
    switch (rootType) {
        case ID: printf("ID]\n\n"); break;
        case NAME: printf("Name]\n\n"); break;
        case DATE: printf("Date]\n\n"); break;
        case DURATION: printf("Duration]\n\n"); break;
        default: return;
    }
    printf("Enter your choice: ");
}

double cmp(node n1, node n2, int type) {//General compare (Negative: less than, Positive: greater than, Zero: equals).
    switch (type) {
        case ID: return n1.id - n2.id;
        case NAME: return strcmp(n1.name, n2.name);
        case DURATION: return n1.duration - n2.duration;
        default:;
    }
    if (type==DATE) {
        int counter=0;
        char date1[11], date2[11];
        char DMY1[3][5], DMY2[3][5];
        strcpy(date1, n1.date);
        strcpy(date2, n2.date);
        char* tok1 = strtok(date1, "/");
        while (tok1!=NULL) {
            strcpy(DMY1[counter++], tok1);
            tok1 = strtok(NULL, "/");
        }
        char* tok2 = strtok(date2, "/");
        counter=0;
        while (tok2!=NULL) {
            strcpy(DMY2[counter++], tok2);
            tok2 = strtok(NULL, "/");
        }
        int x=0;
        for (int i=2;i>=0;i--) {
            x=atoi(DMY1[i]) - atoi(DMY2[i]);
            if (x==0) continue;
            break;
        }
        return x;
    }
    return 0;
}

ptr Insert(node n, ptr p, int type){
    if( p == NULL) {
        p = (ptr)malloc(sizeof(node));
        if( p != NULL)
        {
            *p=n;
            p->left = p->right = NULL;
        }
    }
    else if(cmp(n, *p, type)<0)
        p->left = Insert(n, p->left, type);
    else if(cmp(n, *p, type)>0)
        p->right = Insert(n, p->right, type);
    return p;
}
ptr FindMin(ptr p) {
    if( p!=NULL)
        while(p->left != NULL)
            p = p->left;
    return p;
}
ptr Delete(node n, ptr p, int type) {
    if (p!=NULL) {
        ptr temp;
        if(cmp(n, *p, type)<0)
            p->left = Delete(n, p->left, type);
        else if(cmp(n, *p, type)>0)
            p->right = Delete(n, p->right, type);
        else
            if (p->left && p->right) {
                temp = FindMin(p->right);
                p->id = temp->id;
                p->duration = temp->duration;
                p->isPerformed = temp->isPerformed;
                strcpy(p->name, temp->name);
                strcpy(p->date, temp->date);
                p->right=Delete(*p, p->right, type);
            }
            else {
                temp = p;
                if (p->left==NULL) p=p->right;
                else if (p->right==NULL) p=p->left;
                free(temp->date);
                free(temp->name);
                free(temp);
            }
    }
    return p;
}

ptr SearchByRoot(node n, ptr p) {
    if (p==NULL) return NULL;
    if(cmp(n, *p, rootType)<0)
        return SearchByRoot(n, p->left);
    if(cmp(n, *p, rootType)>0)
        return SearchByRoot(n, p->right);
    return p;
}
ptr SearchAll(node n, ptr p, int type) {
    ptr p2=NULL;
    if (p==NULL) return NULL;
    p2 = SearchAll(n, p->left, type);
    if (cmp(n, *p, type)==0) return p;
    if (p2==NULL) p2 = SearchAll(n, p->right, type);
    return p2;
}

void LoadFromFile(FILE* f) {
    char s[100];
    int counter=0;
    while(fgets(s, sizeof(s), f) != NULL) {
        char infoStr[4][100];;
        char* tok = strtok(s, "#");
        counter=0;
        while (tok!=NULL) {
            strcpy(infoStr[counter++], tok);
            tok = strtok(NULL, "#");
        }
        node n = {atoi(infoStr[0]), (char*)malloc(sizeof(char)*(strlen(infoStr[1])+1)),(char*)malloc(sizeof(char)*(strlen(infoStr[2])+1)), atof(infoStr[3]), 0, NULL, NULL};
        strcpy(n.name, infoStr[1]);
        strcpy(n.date, infoStr[2]);
        root = Insert(n, root, rootType);
    }
    if (counter==0) printf("The File is empty");
}

ptr Search(node n, ptr p, int type) {
    if (rootType==type)
        return SearchByRoot(n, p);
    return SearchAll(n, p, type);
}

void asking(ptr p, int type) { //General function to ask for a type.
    char name[100], date[100], c;
    switch (type) {
        case ID:
            printf("Enter the ID: ");
            scanf("%d", &p->id);
            scanf("%c", &c);
            break;
        case NAME:
            printf("Enter the Name: ");
            gets(name);
            p->name=(char*)malloc(sizeof(char)*(strlen(name)+1));
            strcpy(p->name, name);
            break;
        case DATE:
            printf("Enter the Date (E.g. 25/1/2006): ");
            gets(date);
            p->date=(char*)malloc(sizeof(char)*(strlen(date)+1));
            strcpy(p->date, date);
            break;
        case DURATION:
            printf("Enter the Duration (in hours): ");
            scanf("%lf", &p->duration);
            scanf("%c", &c);
            break;
        default: printf("Invalid type.\n");
    }
    p->isPerformed=0;
}

int isEmpty() {
    return root==NULL;
}

void AddTask() {
    int x=1;
    node n;
    for (int i=0;i<4;i++) asking(&n, i);
    for (int i=0;i<4;i++) x*= Search(n, root, i)==NULL;
    if (x) {
        root = Insert(n, root, rootType);
        printf("The Task is added successfully.\n");
    }
    else printf("There is some attributes that are already exists.\n");
}

void DeleteTask(){
    node n;
    asking(&n, rootType);
    if (Search(n, root, rootType)!=NULL) {
        root = Delete(n, root, rootType);
        printf("The Task is deleted successfully.\n");
    }
    else printf("The Task doesn't exist.\n");
}
void SearchForTask() {
    node n;
    asking(&n, NAME);
    ptr p = Search(n, root, NAME);
    if (p) {
        printf("Task info:\n  %d, %s, %s, %.2f, ", p->id, p->name, p->date, p->duration);
        if(p->isPerformed) printf("Performed\n");
        else printf("Unperformed\n");
    }
    else printf("The Task doesn't exist.\n");
}
void PerformTask() {
    node n;
    asking(&n, rootType);
    ptr p = Search(n, root, rootType);
    if (p) {
        if (p->isPerformed) printf("The Task is already performed.\n");
        else {
            p->isPerformed=1;
            printf("The Task is performed successfully.\n");
        }
    }
    else  printf("The Task doesn't exist.\n");
}
void ViewTasks(ptr p, int performed) {
    if (p!=NULL) {
        ViewTasks(p->left, performed);
        if (performed==p->isPerformed){
            PerformedPrinted=1;
            printf("%d, %s, %s, %.2f, ", p->id, p->name, p->date, p->duration);
            if(p->isPerformed) printf("Performed\n");
            else printf("Unperformed\n");
        }
        ViewTasks(p->right, performed);
    }
}
void RestructureBST(ptr p, int type) {
    if (p!=NULL) {
        RestructureBST(p->left, type);
        RestructureBST(p->right, type);
        root = Insert(*p, root, type);
        free(p);
    }
}
int getSize(ptr p, int x) {
    if (p!=NULL) {
        x = getSize(p->left, x);
        x = getSize(p->right, x);
        return x+1;
    }
    return x;
}
int numberOfLeaves(ptr p, int x) {
    if (p!=NULL) {
        x = numberOfLeaves(p->left, x);
        x = numberOfLeaves(p->right, x);
        if (!p->left && !p->right) return x+1;
    }
    return x;
}
int numberOfInternals(ptr p, int x) {
    if (p!=NULL) {
        x = numberOfInternals(p->left, x);
        x = numberOfInternals(p->right, x);
        if (p->left || p->right) return x+1;
    }
    return x;
}
int getMaxHeight(ptr p) {
    if (p!=NULL) {
        int x1=0, x2=0;
        x1 = getMaxHeight(p->left);
        x2 = getMaxHeight(p->right);
        if (x1>x2) return x1+1;
        return x2+1;
    }
    return -1;
}
void ViewBSTInfo() {
    printf("BST Info. :\n");
    printf("- Size: %d\n", getSize(root, 0));
    printf("- # of Leaves: %d\n", numberOfLeaves(root, 0));
    printf("- # of Internal Nodes: %d\n", numberOfInternals(root, 0));
    printf("- Height: %d\n", getMaxHeight(root));
}
void PrintTasks(int isPerformed) {
    int flag=1;
    if (isPerformed)
        if (rootType!=ID){
            ptr temp=root;
            root=NULL;
            RestructureBST(temp, ID);
        }
        else flag=0;
    else
        if (rootType!=NAME) {
            ptr temp=root;
            root=NULL;
            RestructureBST(temp, NAME);
        }
        else flag=0;
    ViewTasks(root, isPerformed);
    if (flag) {
        ptr temp=root;
        root=NULL;
        RestructureBST(temp, rootType);
    }
}
void ChangeRootType() {
    char type[10];
    int flag=1;
    printf("Based on what type do you want it to change? [choose one: id, name, date, duration]\n");
    gets(type);
    ptr temp=root;
    root=NULL;
    if (!strcmp(type, "id")) {
        if (rootType!=ID){ RestructureBST(temp, ID); flag=0; }
        rootType=ID;
    }
    else if (!strcmp(type, "name")) {
        if (rootType!=NAME){ RestructureBST(temp, NAME); flag=0; }
        rootType=NAME;
    }
    else if (!strcmp(type, "date")) {
        if (rootType!=DATE){ RestructureBST(temp, DATE); flag=0; }
        rootType=DATE;
    }
    else if (!strcmp(type, "duration")){
        if (rootType!=DURATION){ RestructureBST(temp, DURATION); flag=0; }
        rootType=DURATION;
    }
    else {
        printf("Not a valid type.\n");
        root = temp;
        flag=0;
    }
    if (flag) {
        printf("It's already based on \"%s\"\n", type);
        root = temp;
    }
    else printf("It's now based on \"%s\"\n", type);
}
