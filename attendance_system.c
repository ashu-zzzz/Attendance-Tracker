#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct subjects {
    int subj;
    struct subjects* nextsub;
    int *att;
} sub;

typedef struct student {
    char name[50];
    int sap;
    sub* subjects;
    struct student* next;
} stu;

stu* hash[15] = {NULL};
stu* head = NULL;
int nod;

int hashkey(int sap) {
    int sum = 0;
    while (sap > 0) {
        sum += sap % 10;
        sap /= 10;
    }
    return sum % 15;
}

stu* insert(stu* head, int sap, char* naam, int* subs, int num) {
    int key = hashkey(sap);
    stu* newnode = (stu*)malloc(sizeof(stu));
    newnode->sap = sap;
    strcpy(newnode->name, naam);
    newnode->subjects = NULL;
    newnode->next = NULL;

    for (int i = 0; i < num; i++) {
        sub* newsub = (sub*)malloc(sizeof(sub));
        newsub->subj = subs[i];
        newsub->att = (int*)malloc(nod * sizeof(int));
        for (int j = 0; j < nod; j++) {
            newsub->att[j] = -1;
        }
        newsub->nextsub = newnode->subjects;
        newnode->subjects = newsub;
    }

    newnode->next = hash[key];
    hash[key] = newnode;

    if (head == NULL) {
        head = newnode;
    } else {
        stu* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newnode;
    }

    return head;
}

stu* newentry(stu* head) {
    int sap, num;
    char naam[50];
    printf("Enter the SAP ID of the student: ");
    scanf("%d", &sap);
    printf("Enter the name of the student: ");
    scanf("%s", naam);
    printf("Enter the number of subjects opted by this student: ");
    scanf("%d", &num);

    int* subcode = (int*)malloc(num * sizeof(int));
    printf("Enter the subject codes:\n");
    for (int j = 0; j < num; j++) {
        scanf("%d", &subcode[j]);
    }

    head = insert(head, sap, naam, subcode, num);
    free(subcode);
    return head;
}

void free_student(stu* s) {
    sub* subject = s->subjects;
    while (subject) {
        sub* temp = subject;
        subject = subject->nextsub;
        free(temp->att);
        free(temp);
    }
    free(s);
}

stu* delete(int id) {
    int key = hashkey(id);
    stu* curr = hash[key];
    stu* prev = NULL;

    while (curr) {
        if (curr->sap == id) {
            if (prev)
                prev->next = curr->next;
            else
                hash[key] = curr->next;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    stu* scurr = head;
    stu* sprev = NULL;
    while (scurr) {
        if (scurr->sap == id) {
            if (sprev)
                sprev->next = scurr->next;
            else
                head = scurr->next;

            free_student(scurr);
            printf("Deleted SAP ID -> \"%d\".\n", id);
            return head;
        }
        sprev = scurr;
        scurr = scurr->next;
    }

    printf("SAP ID %d not found — cannot delete.\n", id);
    char c;
    printf("Do you want to insert this SAP instead? (Y/N): ");
    scanf(" %c", &c);
    if (c == 'Y' || c == 'y') {
        head = newentry(head);
    } else {
        printf("Okay.\n");
    }

    return head;
}

int total_percentage(stu* temp) {
    sub* subject = temp->subjects;
    int present = 0, total = 0;

    while (subject) {
        for (int i = 0; i < nod; i++) {
            if (subject->att[i] != -1) {
                total++;
                if (subject->att[i] == 1) present++;
            }
        }
        subject = subject->nextsub;
    }

    if (total == 0) return 0;
    float tp = (float)present / total;
    return (int)(tp * 100 + 0.5f);
}

void printatt() {
    printf("\n_\n");
    printf("|        Student Name (SAP)        |     Total Attendance %%           |\n");
    printf("|||\n");

    stu* temp = head;
    while (temp != NULL) {
        char display[100];
        sprintf(display, "%s (%d)", temp->name, temp->sap); 

        int len = strlen(display);
        int space = 34 - len;
        int lspace = space / 2;
        int rspace = space - lspace;

        printf("|");
        for (int i = 0; i < lspace; i++) printf(" ");
        printf("%s", display);
        for (int i = 0; i < rspace; i++) printf(" ");
        printf("|           %03d%%                   |\n", total_percentage(temp));
        printf("|||\n");

        temp = temp->next;
    }
}

int subatt(int code, sub* subject) {
    while (subject && subject->subj != code) {
        subject = subject->nextsub;
    }
    if (!subject) return 0;

    int subtotal = 0, prestotal = 0;
    for (int i = 0; i < nod; i++) {
        if (subject->att[i] != -1) {
            subtotal++;
            if (subject->att[i] == 1) prestotal++;
        }
    }
    if (subtotal == 0) return 0;

    float sp = (float)prestotal / subtotal;
    return (int)(sp * 100 + 0.5f);
}

void printsubatt(int id) {
    stu* temp = head;
    while (temp && temp->sap != id) temp = temp->next;

    if (!temp) {
        printf("Student with SAP ID %d not found.\n", id);
        return;
    }

    printf("\nAttendance for: %s (SAP: %d)\n", temp->name, temp->sap);
    printf("--------------------------------------------------\n");
    printf("|     Subject Code     |     Attendance %%        |\n");
    printf("--------------------------------------------------\n");

    sub* subject = temp->subjects;
    while (subject) {
        int perc = subatt(subject->subj, temp->subjects);
        printf("|        %05d        |          %03d%%             |\n", subject->subj, perc);
        subject = subject->nextsub;
    }

    printf("--------------------------------------------------\n");
}

void subatt_table(int subjectt, int id, int start_day, int start_month) {
    stu* temp = head;
    while (temp && temp->sap != id) temp = temp->next;
    if (!temp) {
        printf("Student with SAP ID %d not found.\n", id);
        return;
    }

    sub* subject = temp->subjects;
    while (subject && subject->subj != subjectt) subject = subject->nextsub;
    if (!subject) {
        printf("Subject %d not found for this student.\n", subjectt);
        return;
    }

    printf("\nAttendance for %s (SAP: %d) in Subject: %d\n", temp->name, temp->sap, subjectt);
    printf(" __________________________________________\n");
    printf("|    Date    |     Attendance (P/A)       |\n");
    printf("|||\n");

    int current_day = start_day;
    int current_month = start_month;
    int daysofmonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};

    for (int i = 0; i < nod; i++) {
        if (current_day > daysofmonth[current_month - 1]) {
            current_day = 1;
            current_month++;
        }

        printf("|   %02d/%02d   |            %c              |\n",
               current_day, current_month,
               subject->att[i] == 1 ? 'P' : (subject->att[i] == 0 ? 'A' : '-'));
        printf("|||\n");

        current_day++;
    }
}

stu* search(int sap) {
    stu* temp = head;
    while (temp != NULL) {
        if (temp->sap == sap) {
            printf("\nStudent Found:\n");
            printf("Name: %s\n", temp->name);
            printf("SAP ID: %d\n", temp->sap);
            printf("Subjects: ");
            sub* subject = temp->subjects;
            while (subject) {
                printf("%d ", subject->subj);
                subject = subject->nextsub;
            }
            printf("\n");
            return temp;
        }
        temp = temp->next;
    }

    printf("Student with SAP ID %d not found.\n", sap);
    return NULL;
}

int main() {
    int daysofmonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int x;
    printf("Enter the number of students you want to enter: ");
    scanf("%d", &x);

    char start_date[6], end_date[6];
    printf("Enter the start date for attendance (DD/MM): ");
    scanf("%s", start_date);
    printf("Enter the end date (DD/MM): ");
    scanf("%s", end_date);

    int start_day, start_month, end_day, end_month;
    sscanf(start_date, "%2d/%2d", &start_day, &start_month);
    sscanf(end_date, "%2d/%2d", &end_day, &end_month);

    nod = 0;
    if (start_month == end_month) {
        nod = end_day - start_day + 1;
    } else {
        nod += daysofmonth[start_month - 1] - start_day + 1;
        for (int m = start_month + 1; m < end_month; m++) {
            nod += daysofmonth[m - 1];
        }
        nod += end_day;
    }

    for (int i = 0; i < x; i++) {
        head = newentry(head);
    }

    for (int d = 0; d < nod; d++) {
        int current_day = start_day + d;
        int current_month = start_month;
        while (current_day > daysofmonth[current_month - 1]) {
            current_day -= daysofmonth[current_month - 1];
            current_month++;
        }

        stu* temp = head;
        while (temp != NULL) {
            sub* subject = temp->subjects;
            while (subject) {
                char present;
                printf("Was %s (%d) present on %02d/%02d for subject code %d? (Y/N): ",
                       temp->name, temp->sap, current_day, current_month, subject->subj);
                scanf(" %c", &present);
                subject->att[d] = (present == 'Y' || present == 'y') ? 1 : 0;
                subject = subject->nextsub;
            }
            temp = temp->next;
        }
    }

    printatt();

    char cc;
    printf("Do you want to see detailed attendance of a student?(y/n)-> ");
    scanf(" %c", &cc);
    if(cc=='y'||cc=='Y'){
        do {
            int id;
            printf("Please enter the student SAP ID -> ");
            scanf("%d", &id);
            printsubatt(id);

            char ccc;
            printf("Do you want to see absent dates of this student? ");
            scanf(" %c", &ccc);
            if(ccc=='y'||ccc=='Y'){
                do {
                    int subject;
                    printf("Enter the subject code to see attendance -> ");
                    scanf("%d", &subject);
                    subatt_table(subject,id,start_day,start_month);
                    printf("Do you want to see another subject? (y/n): ");
                    scanf(" %c", &ccc);
                } while(ccc == 'y' || ccc == 'Y');
            }

            printf("Do you want to check another student? (y/n): ");
            scanf(" %c", &cc);
        } while(cc=='y'||cc=='Y');
    }

    char option;
    do {
        printf("\nDo you want to search (s), delete (d), or exit (e)? ");
        scanf(" %c", &option);
        if (option == 's' || option == 'S') {
            int sid;
            printf("Enter SAP ID to search: ");
            scanf("%d", &sid);
            search(sid);
        } else if (option == 'd' || option == 'D') {
            int sid;
            printf("Enter SAP ID to delete: ");
            scanf("%d", &sid);
            head = delete(sid);
        } else if (option == 'e' || option == 'E') {
            printf("Exiting search/delete section.\n");
        } else {
            printf("Invalid option, try again.\n");
        }
    } while (option != 'e' && option != 'E');
    char pf;
    printf("Do you want to print the final attendance table? (y/n): ");
    scanf(" %c", &pf);
    if (pf == 'y' || pf == 'Y') {
        printatt();
    }

    return 0;
}