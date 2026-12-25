int dataPin = 11;
int clk = 13;
int latch = 10;

byte s1 = B00000000;
byte s2 = B00000000;

/*void shiftOut(uint8_t dataPin, uint8_t clockPin, uint8_t bitOrder, uint8_t val)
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
}*/

/*byte data[16][2] = {
  {B11111110, B11111111},//0
  {B11111101, B11111111},//1
  {B11111011, B11111111},//2
  {B11110111, B11111111},//3
  {B01111111, B11111111},//7
  {B10111111, B11111111},//6
  {B11011111, B11111111},//5
  {B11101111, B11111111},//4
  {B11111111, B11110111},//11
  {B11111111, B11111011},//10
  {B11111111, B11111101},//9
  {B11111111, B11111110},//8
  {B11111111, B01111111},//15
  {B11111111, B10111111},//14
  {B11111111, B11011111},//13
  {B11111111, B11101111},//12
  };
  byte level[4] = {B00100000, B00010000, B00001000, B00000100};*/


byte data[4][2] = {
  {B11111111, B11111111},
  {B11111111, B11111111},
  {B11111111, B11111111},
  {B11111111, B11111111}
};

void displayCube()
{
  byte level = B00100000;
  //for(int k=0; k < t; k++){
  for (int i = 0; i < 4; i++)
  {
    digitalWrite(latch, LOW);
    shiftOut(dataPin, clk, MSBFIRST, data[i][0]);
    shiftOut(dataPin, clk, MSBFIRST, data[i][1]);
    shiftOut(dataPin, clk, MSBFIRST, level);
    digitalWrite(latch, HIGH);
    level = level >> 1;
  //}
  }
}



void set(int col, int lev, bool state)
{

  if ( col <= 3)
    bitWrite(data[lev][0], col, !state);
  if (col > 3 && col < 8)
    bitWrite(data[lev][0], 7 - (col - 4), !state);
  if ( col >= 8 && col <= 11)
    bitWrite(data[lev][1], 3 - (col - 8), !state);
  if (col > 11 && col <= 15)
    bitWrite(data[lev][1], 7 - (col - 12), !state);
 
}




void setup() {

  pinMode(dataPin, OUTPUT);
  pinMode(clk, OUTPUT);
  pinMode(latch, OUTPUT);
}

void loop() {
  
/*for(int j=0; j<4; j++){
for(int i=0; i<16;i++){
set(i,j,1);
for(int l=0; l<50; l++){displayCube(5000);}
set(i,j,0);
}}*/
//set(8,1,1);
for(int j=0; j<4; j++ ){
  for(int b=0; b<16; b++){
  set(b,j,1);
  }
  delay(100);
    for(int l=0; l<500; l++){displayCube();}
  for(int z=0; z<16; z++){
  set(z,j,0);
  }
  }
 for(int v=0; v<16; v+=4){
  for(int c=0; c<4; c++){
  set(v,c,1);
  set(v+1,c,1);
  set(v+2,c,1);
  set(v+3,c,1);    
  }
  for(int r=0; r<500; r++){displayCube();}
  for(int g=0; g<4; g++){
  set(v,g,0);
  set(v+1,g,0);
  set(v+2,g,0);
  set(v+3,g,0);    
  }
 }
for(int r=0; r<4; r++){
  for(int x=0; x<4; x++){ 
  set(r,x,1);
  set(r+4,x,1);
  set(r+8,x,1);
  set(r+12,x,1);
 }
 for(int d=0; d<500; d++){displayCube();}
 for(int w=0;w<4;w++){
  set(r,w,0);
  set(r+4,w,0);
  set(r+8,w,0);
  set(r+12,w,0);
 }
}
 }
  
 




