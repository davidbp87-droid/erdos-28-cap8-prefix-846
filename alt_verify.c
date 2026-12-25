#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Second implementation: for each n, count a in A with n-a in A (boolean lookup). */
int main(void){
    FILE*f=fopen("witness.txt","r"); if(!f){perror("witness.txt");return 1;}
    int A[256],m=0,v; char buf[8192];
    if(!fgets(buf,sizeof buf,f)){return 1;} fclose(f);
    char*p=buf; while(*p>='0'&&*p<='9'){A[m++]=strtol(p,&p,10); if(*p==',')p++;}
    static unsigned char in[100000];
    for(int i=0;i<m;i++) in[A[i]]=1;
    long hist[64]={0}; int bad=0;
    for(int n=0;n<=846;n++){
        int c=0;
        for(int i=0;i<m;i++){int b=n-A[i]; if(b>=0 && in[b]) c++;}
        if(c<1||c>8){printf("BAD n=%d r=%d\n",n,c);bad++;}
        if(c<64)hist[c]++;
    }
    int c847=0; for(int i=0;i<m;i++){int b=847-A[i]; if(b>=0&&in[b])c847++;}
    printf("size=%d bad=%d r847=%d hist:",m,bad,c847);
    for(int k=1;k<=8;k++)printf(" %d:%ld",k,hist[k]);
    printf("\n");
    return (bad||c847!=0||m!=70)?1:0;
}
