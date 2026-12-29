#include <SoftwareSerial.h>
#include <math.h>

SoftwareSerial TwoBoards(10,11);
//10 is RX, 11 is TX

String input;
//define a variable for a pointer to the next character to read in the expression
const char *p; 

double expression_answer();
double getFactor();
int indent = 0;


//defining a function to check whether the current charater, using the pointer, is the one looking for, moving on if it is
bool check(char c) {
  if (*p != c)  {
  return false;
  }
  p++;
  return true;
}

//define a function to read a number from the current position in the expression, moving the pointer past it.
double number() {
  char *endp;
  double num = strtod(p, &endp);
  if (endp == p) {
    return NAN;
  }
  p = endp;
  return num;
}

//define a function to handle brackets, working out the expression inside and then checking for the closing bracket.
double bracket(){
  double result = expression_answer();
  if (check(')')) {
    return result;
  }
  else {
    return NAN;
  }
}

/* define a function to apply to the characters to the right of the current character, covering positve and negative signs,
brackets, square roots and plain numbers, to fulfill mathematical precedence */
double checkfactor() {
  if (check('-')) {
    return -1 * getFactor();
  }
  else if (check('+')) {
    return getFactor();
  }
  else if (check('(')) {
    return bracket();
  }
  else if (strncmp(p, "sqrt(", 5) == 0) {
    p = p + 5;
    double x = bracket();
    return sqrt(x);
  }
  else {
    return number();
  }
}

/*define a function that checks how deeply the expression is nested. An upper limit of 8 is set as an edge case 
to return an error, in order to not overrun Arduino's memory.*/
double getFactor() {
    if (indent >= 8) {  //edge case
    return NAN;
  }
  indent++;
  double result = checkfactor();
  indent--;
  return result;
}

//multiply or divide all the terms in the same precedence with the discovered getFactor return. output the answer
double terms() {
  double answer = getFactor();

  while (true) {
    if (check('*')) {
      answer = answer * getFactor();
    }
    else if (check('/')) {
      double num2 = getFactor();
      if (num2 == 0) { //edge case if the number is being divided by 0 it returns an error.
        return NAN;
      }
      answer = answer/num2;
    }
    else {
      return answer;
    }
  }
}


//finally add or subtract the finalised terms to get the final answer.
double expression_answer() {
  double answer = terms();

  while (true) {
    if (check('+')) {
      answer = answer + terms();
    }
    else if (check('-')) {
      answer = answer - terms();
    }
    else {
      return answer;
    }
  }
}


void setup() {
  TwoBoards.begin(9600);
}


void loop() {
  if (TwoBoards.available() > 0) {
    input = TwoBoards.readStringUntil('\n');
    input.trim(); //to get rid of whtie spaces at back and front
    input.replace(" ", ""); //to get rid of white spaces in the expression

    p = input.c_str(); //set position pointer to the start of the expression. 
    indent = 0;
    double result = expression_answer();

if (*p != '\0' || isnan(result) || isinf(result) || fabs(result) > 4294967040.0) { //tackle the edge cases if no number, or an infinite result or overflow for math consistency.
      TwoBoards.println("Error");
    }
    else {
      TwoBoards.println(result, 1); //give the answer to 1 decimal places.
    }
  }
}

