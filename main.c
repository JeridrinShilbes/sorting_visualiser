#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>



void initArray(int* arr,int n,int* max);
void debugPrint(int* arr,int n,int max);
void printState(int* arr,int n,int max,int highlight);
bool isTile(int a,int max,int cord);
void bSort(int* arr, int n);
void delay(double seconds);
void clearScrn();

int global_variable_MAX;
int sorted=0;
int main()
{
	srand(time(NULL));
	int n=10;
	int* arr=(int*) malloc(sizeof(arr)*n);
	int max=0;
	initArray(arr,n,&max);	
	global_variable_MAX=max;
	clearScrn();
	printState(arr,n,max,-1);
	debugPrint( arr,  n, max);
	bSort(arr,n);
	printState(arr,n,max,-1);
}

void initArray(int* arr,int n,int* max)
{
	for(int i=0;i<n;i++){
		*(arr+i)=100+(rand()%900);
		if(arr[i]> *(max)) *max =arr[i];
	}
}

void debugPrint(int* arr,int n,int max)
{
	printf("Array generated: ");
	for(int i=0;i<n;i++)printf("%d ",*(arr+i));
	printf("\n");
	printf("Max: %d\n",max);
}
void printState(int* arr,int n,int max,int highlight)
{
	for(int i=0;i<10;i++)printf("\n");
	for(int i=0;i<100;i++)
	{
		int c=0;
		for(int j=0;j<110;j++)
		{
			if(j && !(j%(100/n)) )
			{
				if(isTile(arr[c],max,i))
				{
					if(c!=highlight){
						if(c<n-sorted){
							printf("\033[42m   \033[0m");}
						else
						{
							printf("\033[44m   \033[0m");
						}
					}
					else printf("\033[41m   \033[0m");
				}
				else printf("   ");
				c++;
			}
			else printf("   ");
		}
		printf("\n");
	}
	int c=0;
	for(int i=0;i<110;i++)
	{
		if(i && !(i%(100/n)) ){printf("%d",arr[c++]);}
		else printf("   ");
	}
	printf("\n\n");
}
bool isTile(int a,int max,int cord)
{
	return (cord>= 100 - ( (a*100) / max) ) ? true: false;
}

void bSort(int* arr, int n)
{
	for(int i=0;i<n;i++){
	printState(arr,n,global_variable_MAX,-1);
	delay(.5);
	clearScrn();
	for(int j=0;j<n-i-1;j++)
	{
		if(arr[j]>arr[j+1])
		{
			arr[j]=arr[j]^arr[j+1];
			arr[j+1]=arr[j]^arr[j+1];
			arr[j]=arr[j]^arr[j+1];
		}
		printState(arr,n,global_variable_MAX,(arr[j]>arr[j+1])?j:j+1);
		delay(.1);
		clearScrn();
	}
	sorted++;
	}
}
void delay(double seconds)
{
	int microseconds= seconds* 1000000;
	usleep(microseconds);
}
void clearScrn()
{
		printf("\033[H\033[2J");
		fflush(stdout);
}
