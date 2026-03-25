
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<unistd.h> 

#define NOF_PACKETS 10

int main(){

  int packet_sz[NOF_PACKETS],i=0,bucket_size,output_rate,bucket_content=0,time_unit=0;
  srand(time(NULL));
  for(i=0;i<NOF_PACKETS;i++){
    packet_sz[i]=(rand()%100)+1;
    printf("packet[%d] = %d bytes\n",i,packet_sz[i]);
    }
    printf("enter the bucket size\n");
    scanf("%d",&bucket_size);
    printf("Enter the output rate:\n");
    scanf("%d",&output_rate);
    i=0;
    while(i<NOF_PACKETS || bucket_content>=output_rate){
      printf("Time unit=%d\n",time_unit);
      if(i<NOF_PACKETS){
        printf("Incoming packets :%d bytes\n",packet_sz[i]);
        if(packet_sz[i]+bucket_content<=bucket_size){
           bucket_content+=packet_sz[i];
           printf("Package accepted. Bucket content %d bytes\n",bucket_content);
           }
        else{
           printf("bucket overflow\n");
           }
        i++;
     }    
      if(bucket_content>0){
         if(bucket_content>=output_rate){
           printf("Transmiteed %d bytes\n",output_rate);
           bucket_content-=output_rate;
           }
         
         else{
           printf("No data to transfer\n");
         }}
           printf("Bucket content after transmission:%d bytes\n",bucket_content);
           sleep(1);
           time_unit++;
      }  
      
    printf("Simulation ended");
    return 0;
   }   
                  
      