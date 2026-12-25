int dataPin = 11;
int clk = 13;
int latch = 10;

void shiftOut(uint8_t dataPin, uint8_t clockPin, uint8_t bitOrder, uint8_t val)
{
     uint8_t i;

     for (i = 0; i < 8; i++)  {
           if (bitOrder == LSBFIRST)
                 digitalWrite(dataPin, !!(val & (1 << i)));
           else      
                 digitalWrite(dataPin, !!(val & (1 << (7 - i))));
                 
           digitalWrite(clockPin, HIGH);
           digitalWrite(clockPin, LOW);            
     }
}

byte data[8][6] = {
  {B00000000 , B00000000 , B00000000 , B00000000 , B00000000 , B00000000},
  {B00000000 , B00000000 , B00000000 , B00000000 , B00000000 , B00000000},
  {B00000000 , B00000000 , B00000000 , B00000000 , B00000000 , B00000000},
  {B00000000 , B00000000 , B00000000 , B00000000 , B00000000 , B00000000},
  {B00000000 , B00000000 , B00000000 , B00000000 , B00000000 , B00000000},
  {B00000000 , B00000000 , B00000000 , B00000000 , B00000000 , B00000000},
  {B00000000 , B00000000 , B00000000 , B00000000 , B00000000 , B00000000},
  {B00000000 , B00000000 , B00000000 , B00000000 , B00000000 , B00000000},
};

void LEDs(int *arr)
{
  randomSeed(analogRead(0)); 
  //Node *ptr=head;
  for(int i=0; i<128; i++){
    arr[i]=random(0,5);
     set(i%16,i/16,arr[i]); 
    }
}

void set(int col, int lev, int state)
{
  if(state>=0 && state<6) {
    
  for(int i=1;i<4;i++){
      if(col>=0 && col<8){
        bitWrite(data[lev][state-i], col, 0);
      }
      else if(col>7 && col<16){
        bitWrite(data[lev][state+2+i],col-8,0);
      }
  }
    
  if(state>0 && state<4){
    if(col>=0 && col<8){
      bitWrite(data[lev][state-1], col, 1);
  }
    else if(col>7 && col<16){
      bitWrite(data[lev][state+2],col-8,1);
  }
  }
  
  }
  else if(state==4){
    if(col>=0 && col<8){
      bitWrite(data[lev][0], col, 1);
      bitWrite(data[lev][1], col, 1);
    }
  else if(col>7 && col<16){
     bitWrite(data[lev][3], col-8, 1);
     bitWrite(data[lev][4], col-8, 1);
  }
  }
  else if(state==5){
    if(col>=0 && col<8){
      bitWrite(data[lev][1], col, 1);
      bitWrite(data[lev][2], col, 1);
    }
   else if(col>7 && col<16){
    bitWrite(data[lev][4], col-8, 1);
    bitWrite(data[lev][5], col-8, 1);    
   }
  }
}
void swap(int *xp, int *yp) 
{ 
    int temp = *xp; 
    *xp = *yp; 
    *yp = temp; 
}

void bubbleSort(int *arr) 
{ 
   int i, j; 
   for (i = 0; i < 127; i++)       
  
       // Last i elements are already in place    
       for (j = 0; j < 127-i; j++)  
           if (arr[j] > arr[j+1]) 
              swap(&arr[j], &arr[j+1]);
              displayTower(50);
}
/*void InsertionSort(){

  
   // Function to sort array  
    // using insertion sort/ 
    
         
        for (int i = 1; i < 128; ++i) 
        { 
            int key = arr[i]; 
            int j = i - 1; 
            ;
            // Move elements of arr[0..i-1], 
            // that are greater than key,  
            // to one position ahead of 
            // their current position 
            while (j >= 0 && arr[j] > key) 
            { 
                arr[j + 1] = arr[j]; 
                j = j - 1; 
            } 
            arr[j + 1] = key; 
        } 
    }*/ 


/*
void selectionSort( ) 
{ 
    int i, j, min_idx; 
  
    // One by one move boundary of unsorted subarray 
    for (i = 0; i < 127; i++) 
    { 
        // Find the minimum element in unsorted array 
        min_idx = i; 
        for (j = i+1; j < 128; j++) 
          if (arr[j] < arr[min_idx]) 
            min_idx = j; 
  
        // Swap the found minimum element with the first element 
        swap(&arr[min_idx], &arr[i]); 
    } 
} 
*/
void displayTower(int t){
  byte level = B01111111;
  for (int j = 0; j < t; j++)
  {
  for (int i = 0; i < 8; i++)
  {
    digitalWrite(latch, LOW);
    shiftOut(dataPin, clk, MSBFIRST, data[i][0]);
    shiftOut(dataPin, clk, MSBFIRST, data[i][3]);
    shiftOut(dataPin, clk, MSBFIRST, data[i][1]);
    shiftOut(dataPin, clk, MSBFIRST, data[i][4]);
    shiftOut(dataPin, clk, MSBFIRST, data[i][2]);
    shiftOut(dataPin, clk, MSBFIRST, data[i][5]);
    shiftOut(dataPin, clk, MSBFIRST, level);
    digitalWrite(latch, HIGH);
    level = level >> 0;
  }
}
} 



void setup() {

  pinMode(dataPin, OUTPUT);
  pinMode(clk, OUTPUT);
  pinMode(latch, OUTPUT);
}


//int temp;



 void loop() {
  int arr[128];
         LEDs(arr);
         bubbleSort(arr);
}

