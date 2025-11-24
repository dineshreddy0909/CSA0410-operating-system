#include <stdio.h>
int main(){
    int diskSize;
    printf("Enter disk size: ");
    scanf("%d",&diskSize);
    int disk[diskSize];
    for(int i=0;i<diskSize;i++) disk[i]=0;
    int files;
    printf("Enter number of files: ");
    scanf("%d",&files);
    for(int f=0;f<files;f++){
        char name[10]; int len;
        printf("File %d name: ",f+1);
        scanf("%s",name);
        printf("Blocks needed: ");
        scanf("%d",&len);
        int index=-1;
        for(int i=0;i<diskSize;i++) if(!disk[i]){index=i;disk[i]=1;break;}
        if(index==-1){printf("No index block for %s\n",name);continue;}
        int ptr[len],alloc=0;
        for(int i=0;i<diskSize && alloc<len;i++){
            if(!disk[i]){disk[i]=1;ptr[alloc++]=i;}
        }
        if(alloc<len) printf("Not enough blocks for %s\n",name);
        else{
            printf("File %s index block=%d ->",name,index);
            for(int i=0;i<len;i++) printf(" %d",ptr[i]);
            printf("\n");
        }
    }
    printf("Disk map: ");
    for(int i=0;i<diskSize;i++) printf("%d",disk[i]);
    return 0;
}
