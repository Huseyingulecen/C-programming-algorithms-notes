#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>




void buble_sort(int array[], int size){
    
    bool sort_check=false;
    for(int i=0; i<size-1; i++){
        printf("premier for\n");
        printf("Valueur i %d\n", i);
        
        sort_check = true;
        
        for(int j=0; j<size-i-1;j++){
            
            printf("deuxieme for\n");
            printf("Valueur i:%d  valuer j: %d\n", i,j);
            
            if(array[j]>array[j+1]){
                
                printf("dans le if \n");
                printf("Valeur array[j]:%d  valeur array[j+1]:%d \n",array[j],array[j+1]);
                int tmp = array[j];
                
                array[j]= array[j+1];
                array[j+1]=tmp;
                
                sort_check= false;
                
            }
            
        }
        
        if(sort_check){
            break;
        }
    }
} 
//12 11 13 5 6 
void insertion_sort(int array[], int size){
    
    for(int i =1; i<size; i++){
        
        int tmp = array[i];
        int pos =i;
        printf("valeur i: %d\n",i);
        printf("Valeur tmp: %d\n",tmp);
        
        while(pos>0 && array[pos-1]>tmp){
            printf("Dans le while\n");
            printf("valeur i: %d\n",i);
            printf("Valeur tmp: %d\n",tmp);
            printf("avat valeur pos %d array[pos]:%d valeur pos-1:%d array[pos-1]: %d\n",pos,array[pos],pos-1,array[pos-1]);
            array[pos]=array[pos-1];
            //array[pos-1]= tmp;
            printf("valeur pos %d array[pos]:%d valeur pos-1%d array[pos-1]: %d\n",pos,array[pos],pos-1,array[pos-1]);
            pos = pos-1;
        }
        array[pos]=tmp;
    }
}

void selection_sort(int array[], int size){
    int value_min_index;
    
    for(int i=0; i<size-1;i++){
        
        value_min_index = i;
        
        for(int j=i+1; j<size; j++){
            
            if(array[value_min_index]>array[j]){
                
                value_min_index = j;
            }
        }
        int tmp=array[i];
        
        array[i]=array[value_min_index];
        array[value_min_index]= tmp;
    }
}

int main(){
    
    printf("---------Buble sort---------");
    int array[]= {8,10,12,4};
    
    int lenght = sizeof(array)/sizeof(array[0]);
    
    buble_sort(array,lenght);
    
    printf("---------Insertion Sort---------");
    
    int array1[]= {12,11,13,5,6};
    
    int lenght_array1=sizeof(array1)/sizeof(array1[9]);
    
    insertion_sort(array1,lenght_array1);
    
    printf("---------Insertion Sort---------");
    
    selection_sort(array1,lenght_array1);
    
    
    return EXIT_SUCCESS;
}
