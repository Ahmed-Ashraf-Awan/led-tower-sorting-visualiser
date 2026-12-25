#include <time.h>       //Library for timing functions
#include <stdio.h>      //Standard input output and function libraries
#include <stdlib.h>

#define RED_NUM 16      //Number of red leds
#define GREEN_NUM 16    //number of green leds
#define BLUE_NUM 16     //number of blue leds
#define LEVELS 8        //number of levels


const int red[RED_NUM] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 22, 23, 24};                  //Pin numbers of Arduino Mega used for each column of color and levels is defined.
const int green[GREEN_NUM] = {25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40};
const int blue[BLUE_NUM] = {41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, A8, A9, A10};
const int levels[LEVELS] = {A0, A1, A2, A3, A4, A5, A6, A7};
int tmp[128] = {0};     //Array to hold data in 1D so it can be easily sorted.


int data[8][16] = {               //(white, red, green, blue, purple) 1, 2, 3, 4, 5  &  0 for off (Array thus holds data for all LEDs systematically for implementation)
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},     //Each row in array represents a layer in the LED tower
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void set(int col, int lev, int colour) //set colour for a specific LED
{
  data[lev][col] = colour;
}

void displayCube()                    //Print or implement on the tower
{
  for (int i = 0; i < LEVELS; i++)    //display layer wise
  {
    digitalWrite(levels[i], LOW);     //display each led in that layer (set to 'LOW' as each layer has a common cathode)
    for (int j = 0; j < 16; j++)    
    {
      if (data[i][j] == 0)            //The LED is set to not light up
      {
        digitalWrite(red[j], LOW);
        digitalWrite(green[j], LOW);
        digitalWrite(blue[j], LOW);
      }
      else if (data[i][j] == 1)    //For white all colours are used
      {
        digitalWrite(red[j], HIGH);
        digitalWrite(green[j], HIGH);
        digitalWrite(blue[j], HIGH);
      }
      else if (data[i][j] == 2)    //For red only red is used
      {
        digitalWrite(red[j], HIGH);
        digitalWrite(green[j], LOW);
        digitalWrite(blue[j], LOW);
      }
      else if (data[i][j] == 3)    //For green only green is used
      {
        digitalWrite(red[j], LOW);
        digitalWrite(green[j], HIGH);
        digitalWrite(blue[j], LOW);
      }
      else if (data[i][j] == 4)    //For blue only blue is used
      {
        digitalWrite(red[j], LOW);
        digitalWrite(green[j], LOW);
        digitalWrite(blue[j], HIGH);
      }
      else if (data[i][j] == 5)    //For Purple red and green are lit up in an LED
      {
        digitalWrite(red[j], HIGH);
        digitalWrite(green[j], HIGH);
        digitalWrite(blue[j], LOW);
      }

    }
    delay(5);                      //A delay of 5 milli seconds
    digitalWrite(levels[i], LOW);  //The layer is set to off as we head to next layer display with next iteration of loop.
  }
}

void printData()                   //Function to monitor data on serail monitor in Arduino IDE.
{
  for (int i = 0; i < 8; i++)
  {
    for (int j = 0; j < 16; j++)
      Serial.print(data[i][j]); Serial.print(" ");    //Functions used to print data on serail monitor.
    Serial.println();
  }
}


void swap(int *xp, int *yp)   //Function to swap data using pointers.
{
  int temp = *xp;
  *xp = *yp;
  *yp = temp;
}
void bubbleSort(int arr[], int n)   //Bubble sort function to sort values assigned value of colour in array
{
  int i, j;
  for (i = 0; i < n - 1; i++)
    for (j = 0; j < n - i - 1; j++)
    {
      if (arr[j] > arr[j + 1])
        swap(&arr[j], &arr[j + 1]);
      copy(false);                           //copy to data array
      unsigned long t1 = millis();
      while (millis() - t1 <= 500)           //print it each step
        displayCube();
    }
}


void copy(bool a)       //Used to interchange data between a 1D and 2D array for use in sorting and display respectively.
{
  if (a)   //if true, copy from data to tmp for sorting
  {
    int z = 0;
    for (int i = 0; i < 8; i++)
      for (int j = 0; j < 16; j++)
      {
        tmp[z] = data[i][j];
        z++;
      }
  }
  else    //if false, copy from sorted to data for printing
  {
    for (int i = 0; i < 128; i++)
      data[i / 16][i % 8] = tmp[i];
  }
}

void sort()   //Displays raw data and then
{
  printData();
  copy(true);
  bubbleSort(tmp, 128);
}

void randSet()    //Function to randomly assign values of colour to LEDs
{
  for (int i = 0; i < 8; i++)
    for (int j = 0; j < 16; j++)
      data[i][j] = rand() % 6;
}

void setup()    //To set things for one time processing in code
{
  Serial.begin(9600);   //Beginning serial communication for analog pins used
  srand(time(NULL));    //Setting for random function used in the code
  for (int i = 0; i < 16; i++)
  {
    pinMode(red[i], OUTPUT);
    pinMode(green[i], OUTPUT);
    pinMode(blue[i], OUTPUT);
  }
  for (int i = 0; i < 8; i++)
    pinMode(levels[i], OUTPUT);
}
void loop()    //For continuous loop processing
{
  randSet();
  sort();
}

