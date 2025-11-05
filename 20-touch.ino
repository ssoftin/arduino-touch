// y+ black
// y- white
// x+ red
// x- green

// red-green 362
// black-white 1253


#define YP A2
#define YM 8
#define XP A3
#define XM 9

// #define XMIN 63
// #define XMAX 968
// #define YMIN 149
// #define YMAX 857

#define XMIN 120//110
#define XMAX 890//900
#define YMIN 50//57
#define YMAX 970


// int xm = 1023;
// int xM = 0;
// int ym = 1023;
// int yM = 0;


bool readTouch(int& x, int& y) {
  pinMode(XP, OUTPUT); 
  pinMode(XM, OUTPUT); 
  pinMode(YP, INPUT); 
  pinMode(YM, INPUT); 
  digitalWrite(XP, HIGH);
  digitalWrite(XM, LOW);
  x = analogRead(YP);

  pinMode(XP, INPUT); 
  pinMode(XM, INPUT); 
  pinMode(YP, OUTPUT); 
  pinMode(YM, OUTPUT); 
  digitalWrite(YP, HIGH);
  digitalWrite(YM, LOW);
  y = analogRead(XP);

  pinMode(XP, INPUT); 
  pinMode(XM, OUTPUT); 
  pinMode(YP, INPUT); 
  pinMode(YM, OUTPUT); 
  digitalWrite(XM, LOW);
  digitalWrite(YM, HIGH);

  int z = 1023 - analogRead(YP) + analogRead(XP);
  return z > 100;
}


void insert_sort(int array[], uint8_t size) {
  uint8_t j;
  int save;

  for (int i = 1; i < size; i++) {
    save = array[i];
    for (j = i; j >= 1 && save < array[j - 1]; j--) array[j] = array[j - 1];
    array[j] = save;
  }
}


bool filter(int& x, int& y) {
  static int samplesNum = 5;
  int samplesX[samplesNum];
  int samplesY[samplesNum];

  int error = 0;
  for (int i = 0; i < samplesNum; i++) {
    while (true) {
      if (error >= samplesNum / 2) return false;
      if (readTouch(samplesX[i], samplesY[i])) break;
      delay(1);
      error++;
    }
  }

  insert_sort(samplesX, samplesNum);
  insert_sort(samplesY, samplesNum);

  x = samplesX[samplesNum / 2];
  y = samplesY[samplesNum / 2];
  return true;
}


void touch() {
  static bool press = false;
  static uint32_t x = 0;
  static uint32_t y = 0;

  int xr;
  int yr;
  bool t = filter(xr, yr);
  if (!press && !t) return;
  press = t;

  if (press) {
    x = xr;
    y = yr;
    if (x < XMIN) x = XMIN;
    if (x > XMAX) x = XMAX;
    if (y < YMIN) y = YMIN;
    if (y > YMAX) y = YMAX;
  }

  int xn = (x - XMIN) * 10000 / (XMAX - XMIN);
  int yn = (y - YMIN) * 10000 / (YMAX - YMIN);

    // Serial.print(x);
    // Serial.print(":");
    // Serial.print(y);
    // Serial.print("   ");

    // Serial.print(xn);
    // Serial.print(":");
    // Serial.print(yn);
    // Serial.print("\n");
 touchScreen.touch(press, yn, 10000 - xn);
}


/*
900 - 9480

(900-110) * (10000 / (900-110))
790 * 12 = 9480




*/
