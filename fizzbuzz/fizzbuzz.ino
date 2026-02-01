using namespace std;
int i

void setup() {
  // initialize serial communication at 9600 bits per second:
  Serial.begin(9600);
  i = 0;
}

void loop() {
  i++;
  if(i == 20000) {
    i = 0;
  }
  Serial.println(fizzbuzz(i));
  delay(1000);
}

String fizzbuzz(int i) {
  String result;//fizzbuzz\0 is 9 chars
  
  if(i % 15 == 0) {
    result = "fizzbuzz";
  } else if(i % 3 == 0) {
    result = "fizz";
  } else if(i % 5 == 0) {
    result = "buzz";
  } else {
    result = String(i);
  }
  return result;
}
