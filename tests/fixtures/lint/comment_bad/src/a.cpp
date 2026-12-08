// first line
int a = 1;  // trailing
/* block */ int b = 2;
int c = 3; /* after */
/* starts here
   ends here */
int d = 9'000;         // after a digit separator
char e = '"';          // after a quote character
const char* f = "\"";  // after an escaped quote
int g = 10'000;        // after a zero and a digit separator
const char* q = "a";   // it says "b"
int k = f('\'', 0);    // it's
char32_t u = U'a';     // it's
