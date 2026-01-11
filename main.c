#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

#define MIN 0
#define MAX 1

typedef struct LinkedList LinkedList;
struct LinkedList
{
  int data;
  LinkedList *next;
};
LinkedList *head;
LinkedList *tail;

int getValidInteger (int lowerBound, int upperBound);
float averageIntegerArray(int values[], int count);
int findExtremeInIntegerArray(int min0rMax, int values[], int count);

void buildLinkedListFromString(char string[]);
void addNodeToList(LinkedList **headPointer, LinkedList **tailPointer,
     LinkedList *node);
LinkedList *getNode(char string[], int spaceIndex);
int getNumber();

/* Height Statisticamator Programming Assignment */

int main (int argc, char** argv)
{
    char input[MAX_LENGTH];
    fgets(input, MAX_LENGTH, stdin);
   
    while (input[0] != 'q')
    {
       buildLinkedListFromString(input);
    int numHeights = getNumber();
    while (numHeights < 1 || numHeights > 100) {
         numHeights = getNumber();
    }

    int heights[numHeights];
    for (int i = 0; i < numHeights; i++) {
       int h = getNumber();
       while (h < 1 || h > 96) {
           h = getNumber();
       }
       heights[i] = h;
   }

   float avg = averageIntegerArray(heights, numHeights);
   int min = findExtremeInIntegerArray(MIN, heights, numHeights);
   int max = findExtremeInIntegerArray(MAX, heights, numHeights);

   printf("%.2f %d %d\n", avg, min, max);
   fgets(input, MAX_LENGTH, stdin);
  }
    return 0;
}

int getValidInteger(int lowerBound, int upperBound) {
    int value = getNumber();
    while (value < lowerBound || value > upperBound) {
        value = getNumber();
    }
    return value;
}

float averageIntegerArray(int values[], int count) {
      int sum = 0;
      for (int i = 0; i < count; i++) {
          sum += values[i];
      }
      return (float)sum/ count;
}

int findExtremeInIntegerArray(int min0rMax, int values[], int count) {
    int extreme = values[0];
    for (int i = 1; i < count; i++) {
        if (min0rMax == MIN && values[i] < extreme)
            extreme = values[i];
        else if (min0rMax == MAX && values[i] > extreme)
            extreme = values[i];
    }
    return extreme;
}

void buildLinkedListFromString(char string[])
{
    int spaceIndex = -1;
    char *result = NULL;
    result = strchr(string, ' ');
    char *stringStart = &string[0];
  
    while (result !=NULL)
    {
        spaceIndex = result - stringStart;
        LinkedList *node = getNode(stringStart, spaceIndex);
        addNodeToList(&head, &tail, node);
     
        string = &string[0] + spaceIndex + 1;
        result = strchr(string, ' ');
        stringStart = &string[0];
    }
   
    LinkedList *node = getNode(stringStart,
        strlen(stringStart));
    addNodeToList(&head, &tail, node);
}

void addNodeToList(LinkedList **headPointer, LinkedList **tailPointer,
    LinkedList *node)
{
    if (*headPointer == NULL)
    {
        *headPointer = node;
    }
    else
    {
       (*tailPointer)->next = node;
    }
    *tailPointer = node;
}

LinkedList *getNode(char string[], int length)
{
  char* intString = malloc((length + 1) * sizeof(char));
  strncpy(intString, string, length);
  intString[length] = '\0';
  int value = atoi(intString);

  free(intString);
  intString = NULL;

  LinkedList *node;
  node = malloc(sizeof(struct LinkedList));
  node->data = value;
  node->next = NULL;
  return node;
}

int getNumber()
{
   int value;
   if (head != NULL)
   {
      value = head->data;
      LinkedList *temp = head;
      head = head->next;
      free(temp);
   }
   else
   {
       value = -1;
   }
   return value;
}

            