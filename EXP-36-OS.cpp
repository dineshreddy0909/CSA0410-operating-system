#include <stdio.h>
int main(){
    int diskSize;
    printf("Enter disk size: ");
    scanf("%d",&diskSize);
    int used[diskSize], next[diskSize];
    for(int i=0;i<diskSize;i++){used[i]=0;next[i]=-1;}
    int files;
    printf("Enter number of files: ");
    scanf("%d",&files);
    for(int f=0;f<files;f++){
        char name[10]; int len;
        printf("File %d name: ",f+1);
        scanf("%s",name);
        printf("File %d blocks needed: ",f+1);
        scanf("%d",&len);
        int first=-1,last=-1,alloc=0;
        for(int i=0;i<diskSize && alloc<len;i++){
            if(!used[i]){
                used[i]=1;
                if(first==-1) first=i;
                if(last!=-1) next[last]=i;
                last=i;
                alloc++;
            }
        }
        if(alloc<len) printf("Not enough space for %s\n",name);
        else{
            printf("File %s chain: ",name);
            for(int cur=first;cur!=-1;cur=next[cur])
                printf("%d ",cur);
            printf("\n");
        }
    }
    printf("Disk map: ");
    for(int i=0;i<diskSize;i++) printf("%d",used[i]);
    return 0;
}
