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

#define XMIN 120
#define XMAX 890
#define YMIN 50
#define YMAX 970

#define TIMEOUT 100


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


bool touch_filter(uint32_t& x, uint32_t& y) {
  static int samplesNum = 5;
  int samplesX[samplesNum];
  int samplesY[samplesNum];

  for (int i = 0; i < samplesNum; i++) {
    if (!readTouch(samplesX[i], samplesY[i])) return false;
    delay(1);
  }

  insert_sort(samplesX, samplesNum);
  insert_sort(samplesY, samplesNum);

  x = samplesX[samplesNum / 2];
  y = samplesY[samplesNum / 2];
  return true;
}

void touch_timeout() {

  static bool press = false;
  static uint32_t last_press = 0;

  uint32_t x = 0;
  uint32_t y = 0;
  bool t = touch_filter(x, y);

  if (t) {
    press = true;
    last_press = millis();
    
    if (x < XMIN) x = XMIN;
    if (x > XMAX) x = XMAX;
    if (y < YMIN) y = YMIN;
    if (y > YMAX) y = YMAX;
    int xn = (x - XMIN) * 10000 / (XMAX - XMIN);
    int yn = (y - YMIN) * 10000 / (YMAX - YMIN);

    touchScreen.touch(true, yn, 10000 - xn);
  }

  if (millis() - last_press > TIMEOUT) {
    touchScreen.touch(false, 0, 0);
  }
}


