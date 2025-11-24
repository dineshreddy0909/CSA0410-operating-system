#include <stdio.h>
int main(){
    int diskSize;
    printf("Enter disk size (blocks): ");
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
        printf("File %d length: ",f+1);
        scanf("%d",&len);
        int found=0;
        for(int start=0;start<=diskSize-len;start++){
            int ok=1;
            for(int b=0;b<len;b++)
                if(disk[start+b]==1){ok=0;break;}
            if(ok){
                for(int b=0;b<len;b++) disk[start+b]=1;
                printf("Allocated %s from %d to %d\n",name,start,start+len-1);
                found=1;break;
            }
        }
        if(!found) printf("No space for %s\n",name);
    }
    printf("Disk map: ");
    for(int i=0;i<diskSize;i++) printf("%d",disk[i]);
    return 0;
}
