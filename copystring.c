#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define bool unsigned short int

#define true 1
#define false 0

typedef struct Timer {

  long int lifetime;

  long int start_time;
} Timer;

bool isTimerDone(Timer *timer) {

  if (time(0) - timer->start_time >= timer->lifetime) {
    return true;
  } else {
    return false;
  }
}

int main(void) {

  // ignore this. it doesnt matter
  char input[100];

  const char *greetings[] = {"Hello!", "Welcome!", "hi bro"};

  // this is a bool. 1 - true, 0 - false
  unsigned short int write_enable_selected_greeting = 1;

  // create a timer to wait before the for loop
  Timer before_for = {3, time(0)};

  // define this with randomly choosing a greeting
  // lets say the default greeting is the first one, "hello"
  char *selected_greeting = greetings[0];

  while (1) {

    // printf("%ld\n", time(0));

    // seed the rng
    srand(time(0));

    // the random number
    const unsigned int rng = rand();

    if (write_enable_selected_greeting) {

      selected_greeting = greetings[rng % 3];

      write_enable_selected_greeting = 0;
    }

    // if timer is completed
    if (isTimerDone(&before_for)) {

      for (int i = 0; i < 25; i++) {

        printf("%s\n", selected_greeting);
      }

      // then reset the start time for the timer
      before_for.start_time = time(0);

      // and also let there be a new greeting
      write_enable_selected_greeting = 1;
    }

    // ignore these. they dont matter
    printf("the selected greeting was: %s\n", selected_greeting);
    printf("Press any key to continue\n");
    fgets(input, 100, stdin);
  }

  return 0;
}
