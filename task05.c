#include <stdio.h>
#include <string.h>

#define MAX 200
#define LEN 200

int countWords(char *p) {
    char t[LEN];
    strcpy(t, p);
    int c = 0;
    char *x = strtok(t, " ");
    while(x) {
        c++;
        x = strtok(NULL, " ");
    }
    return c;
}

void load(char a[][LEN], int *n) {
    FILE *f = fopen("tags.txt", "r");
    *n = 0;
    if(!f) return;
    while(*n < MAX && fgets(a[*n], LEN, f)) {
        a[*n][strcspn(a[*n], "\n")] = 0;
        (*n)++;
    }
    fclose(f);
}

void save(char a[][LEN], int n) {
    FILE *f = fopen("tags.txt", "w");
    for(int i=0;i<n;i++)
        fprintf(f, "%s\n", a[i]);
    fclose(f);
}

void addTag(char a[][LEN], int *n, char *p) {
    if(countWords(p) < 5 || countWords(p) > 7) return;
    strcpy(a[*n], p);
    (*n)++;
}

void deleteTag(char a[][LEN], int *n, char *p) {
    for(int i=0;i<*n;i++)
        if(strcmp(a[i], p) == 0) {
            for(int j=i;j<*n-1;j++)
                strcpy(a[j], a[j+1]);
            (*n)--;
            break;
        }
}

void updateTag(char a[][LEN], int n, char *old, char *nw) {
    if(countWords(nw) < 5 || countWords(nw) > 7) return;
    for(int i=0;i<n;i++)
        if(strcmp(a[i], old) == 0) {
            strcpy(a[i], nw);
            break;
        }
}

void searchTag(char a[][LEN], int n, char *p) {
    for(int i=0;i<n;i++)
        if(strstr(a[i], p))
            printf("%d: %s\n", i+1, a[i]);
}

void showAll(char a[][LEN], int n) {
    for(int i=0;i<n;i++)
        printf("%d: %s\n", i+1, a[i]);
}

int main() {
    char a[MAX][LEN];
    int n = 0;
    load(a, &n);

    while(1) {
        int op;
        printf("\n1 Add\n2 Delete\n3 Update\n4 Search\n5 Show\n-1 Exit\nChoice: ");
        scanf("%d",&op);
        getchar();

        if(op == -1) break;

        if(op == 1) {
            char s[LEN];
            printf("Tag: ");
            fgets(s, LEN, stdin);
            s[strcspn(s,"\n")] = 0;
            addTag(a, &n, s);
        }

        if(op == 2) {
            char s[LEN];
            printf("Delete: ");
            fgets(s, LEN, stdin);
            s[strcspn(s,"\n")] = 0;
            deleteTag(a, &n, s);
        }

        if(op == 3) {
            char old[LEN], nw[LEN];
            printf("Old: ");
            fgets(old, LEN, stdin);
            old[strcspn(old,"\n")] = 0;
            printf("New: ");
            fgets(nw, LEN, stdin);
            nw[strcspn(nw,"\n")] = 0;
            updateTag(a, n, old, nw);
        }

        if(op == 4) {
            char s[LEN];
            printf("Search: ");
            fgets(s, LEN, stdin);
            s[strcspn(s,"\n")] = 0;
            searchTag(a, n, s);
        }

        if(op == 5) {
            showAll(a, n);
        }
    }

    save(a, n);
    return 0;
}
