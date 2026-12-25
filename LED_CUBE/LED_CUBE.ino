#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#define RED_NUM 16      //Number of red leds
#define GREEN_NUM 16    //number of green leds
#define BLUE_NUM 16     //number of blue leds
#define LEVELS 8        //number of levels


const int red[RED_NUM] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 22, 23, 24};
const int green[GREEN_NUM] = {25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40};
const int blue[BLUE_NUM] = {41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, A8, A9, A10};
const int levels[LEVELS] = {A0, A1, A2, A3, A4, A5, A6, A7};
int tmp[128] = {0};


int data[8][16] = {               //(white, purple, red, green, blue) 1, 2, 3, 4, 5  &  0 for off
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void set(int col, int lev, int colour) //set colour
{
  data[lev][col] = colour;
}

void displayCube()
{
  for (int i = 0; i < LEVELS; i++)   //display layer wise
  {
    digitalWrite(levels[i], HIGH);
    for (int j = 0; j < 16; j++)    //display each led in that layer
    {
      if (data[i][j] == 0)
      {
        digitalWrite(red[j], LOW);
        digitalWrite(green[j], LOW);
        digitalWrite(blue[j], LOW);
      }
      else if (data[i][j] == 1)
      {
        digitalWrite(red[j], HIGH);
        digitalWrite(green[j], HIGH);
        digitalWrite(blue[j], HIGH);
      }
      else if (data[i][j] == 2)
      {
        digitalWrite(red[j], HIGH);
        digitalWrite(green[j], LOW);
        digitalWrite(blue[j], LOW);
      }
      else if (data[i][j] == 3)
      {
        digitalWrite(red[j], LOW);
        digitalWrite(green[j], HIGH);
        digitalWrite(blue[j], LOW);
      }
      else if (data[i][j] == 4)
      {
        digitalWrite(red[j], LOW);
        digitalWrite(green[j], LOW);
        digitalWrite(blue[j], HIGH);
      }
      else if (data[i][j] == 5)
      {
        digitalWrite(red[j], HIGH);
        digitalWrite(green[j], HIGH);
        digitalWrite(blue[j], LOW);
      }

    }
    delay(5);
    digitalWrite(levels[i], LOW);
  }
}

void printData()
{
  for (int i = 0; i < 8; i++)
  {
    for (int j = 0; j < 16; j++)
      Serial.print(data[i][j]); Serial.print(" ");
    Serial.println();
  }
}


void swap(int *xp, int *yp)
{
  int temp = *xp;
  *xp = *yp;
  *yp = temp;
}
void bubbleSort(int arr[], int n)
{
  int i, j;
  for (i = 0; i < n - 1; i++)
    for (j = 0; j < n - i - 1; j++)
    {
      if (arr[j] > arr[j + 1])
        swap(&arr[j], &arr[j + 1]);
      copy(false);                           //copy to data array
      unsigned long t1 = millis();
      while (millis() - t1 <= 500)           //print it
        displayCube();
    }
}


void copy(bool a)
{
  if (a)   //if true copy from data to tmp for sorting
  {
    int z = 0;
    for (int i = 0; i < 8; i++)
      for (int j = 0; j < 16; j++)
      {
        tmp[z] = data[i][j];
        z++;
      }
  }
  else    //if false copy from sorted to data for printing
  {
    for (int i = 0; i < 128; i++)
      data[i / 16][i % 8] = tmp[i];
  }
}

void sort()
{
  printData();
  copy(true);
  bubbleSort(tmp, 128);
}

void randSet()
{
  for (int i = 0; i < 8; i++)
    for (int j = 0; j < 16; j++)
      data[i][j] = rand() % 6;
}

void setup()
{
  Serial.begin(9600);
  srand(time(NULL));
  for (int i = 0; i < 16; i++)
  {
    pinMode(red[i], OUTPUT);
    pinMode(green[i], OUTPUT);
    pinMode(blue[i], OUTPUT);
  }
  for (int i = 0; i < 8; i++)
    pinMode(levels[i], OUTPUT);
}
void loop()
{
  set(0, 1, 2);
  displayCube();
}

