//www.elegoo.com
//2016.12.8

// Define Pins
#define BLUE 3
#define GREEN 5
#define RED 6

// 0: normal operation   non-zero: test failure
int state = 0;

// this hashmap is just a sparse array, i can make it a proper hashmap if I want to by hashing a string to index
class Hash {
  private:
  float* contents = 0;
  int size;
  public:
  Hash(int size = 16) {
    contents = (float*)malloc(sizeof(*contents) * size);
    this->size = size;
  }
  ~Hash() {
    free(contents);
    contents = NULL;
  }
  bool add(int key, float value) {
    if(key >= size)
      return 0;
    contents[key] = value;
    return 1;
  }
  float get(int key) {
    if(key >= size)
      return -1;
    return contents[key];
  }
};

// value: between 0 and 255   scalar: between 0 and 1
void analogueBWrite(uint8_t pin, int value) {
  float scalar = 0.1;
  analogWrite(pin, (int)(value * scalar));
}

void fullAnalogueBWrite(int valueR, int valueG, int valueB, int delayTime = 0) {
  analogueBWrite(RED, valueR);
  analogueBWrite(GREEN, valueG);
  analogueBWrite(BLUE, valueB);
  if(delayTime != 0)
    delay(delayTime);
}

void testHash() {
  Hash subject = Hash(5);
  bool t1_returnVal = subject.add(2, 0.2);
  if(!(t1_returnVal && subject.get(2) == 0.2)) {
    state = 1;
    return;
  }
  bool t2_returnVal = subject.add(7, 0.7);
  if(!(!t2_returnVal && subject.get(7) == ((float)-1))) {
    state = 2;
    return;
  }
  Hash subject2 = Hash();
  bool t3_returnVal1 = subject2.add(1, 0.1);
  bool t3_returnVal2 = subject2.add(16, 0.16);
  if(!( (t3_returnVal1 && !t3_returnVal2) && (subject2.get(1) == 0.1 && subject2.get(16) == -1) )) {
    state = 3;
    return;
  }
}

void displayFailure(int testNum) {
  for(int i = 0; i < testNum; i++) {
    fullAnalogueBWrite(255, 0, 0);
    delay(200);
    fullAnalogueBWrite(0, 0, 0);
    delay(400);
  }
  delay(700);
}

void setup()
{
pinMode(RED, OUTPUT);
pinMode(GREEN, OUTPUT);
pinMode(BLUE, OUTPUT);
analogueBWrite(RED, 111);
analogueBWrite(GREEN, 0);
analogueBWrite(BLUE, 0);

testHash();
}


// define variables
int redValue;
int greenValue;
int blueValue;

// main loop
void loop()
{
  if(state != 0) {
    displayFailure(state);
    return;
  }

  #define delayTime 10 // fading time between colors

  redValue = 255; // choose a value between 1 and 255 to change the color.
  greenValue = 0;
  blueValue = 0;

  for(int i = 0; i < 255; i += 1) // fades out red bring green full when i=255
  {
    redValue -= 1;
    greenValue += 1;
    // The following was reversed, counting in the wrong directions
    // analogWrite(RED, 255 - redValue);
    // analogWrite(GREEN, 255 - greenValue);
    analogueBWrite(RED, redValue);
    analogueBWrite(GREEN, greenValue);
    delay(delayTime);
  }

  redValue = 0;
  greenValue = 255;
  blueValue = 0;

  for(int i = 0; i < 255; i += 1) // fades out green bring blue full when i=255
  {
    greenValue -= 1;
    blueValue += 1;
    // The following was reversed, counting in the wrong directions
    // analogWrite(GREEN, 255 - greenValue);
    // analogWrite(BLUE, 255 - blueValue);
    analogueBWrite(GREEN, greenValue);
    analogueBWrite(BLUE, blueValue);
    delay(delayTime);
  }

  redValue = 0;
  greenValue = 0;
  blueValue = 255;

  for(int i = 0; i < 255; i += 1) // fades out blue bring red full when i=255
  {
    // The following code has been rearranged to match the other two similar sections
    blueValue -= 1;
    redValue += 1;
    // The following was reversed, counting in the wrong directions
    // analogWrite(BLUE, 255 - blueValue);
    // analogWrite(RED, 255 - redValue);
    analogueBWrite(BLUE, blueValue);
    analogueBWrite(RED, redValue);
    delay(delayTime);
  }
}

