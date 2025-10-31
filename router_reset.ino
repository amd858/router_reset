const int buttonPin = 2;
const int ledPin = 3;
const int outputLedPin = 4;
const int output2596 = 5;


enum ButtonState {
  BUTTON_STATE_IDLE,
  BUTTON_STATE_DEBOUNCE_PRESS,
  BUTTON_STATE_PRESSED,
  // BUTTON_STATE_HELD_3S,
  BUTTON_STATE_DEBOUNCE_RELEASE,
  // BUTTON_STATE_RELEASED
};
enum RouterState {
  ROUTER_IDLE,
  ROUTER_RESTART,
  ROUTER_WAIT
};


bool isButtonRawPressed() {
  return digitalRead(buttonPin) == LOW;
}

void setLedBrightness(int value) {
  analogWrite(ledPin, value);
}
void setOutputLedState(bool value) {
  digitalWrite(outputLedPin, value);
  digitalWrite(output2596, !value);
  
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(outputLedPin, OUTPUT);
  digitalWrite(outputLedPin, HIGH);
  digitalWrite(output2596, LOW);
  setLedBrightness(0);
  Serial.begin(115200);
}

ButtonState button_processing(ButtonState state) {
  static unsigned int counter = 0;
  switch (state) {
    case BUTTON_STATE_IDLE:
      if (isButtonRawPressed()) {
        state = BUTTON_STATE_DEBOUNCE_PRESS;
        setLedBrightness(30);
      }
      break;
    case BUTTON_STATE_DEBOUNCE_PRESS:
      if (!isButtonRawPressed()) {
        setLedBrightness(0);
        state = BUTTON_STATE_IDLE;
        counter = 0;
      } else {
        if (counter >= 100) {
          state = BUTTON_STATE_PRESSED;
          counter = 0;
          setLedBrightness(255);
        } else {
          counter++;
        }
      }
      break;
    case BUTTON_STATE_PRESSED:
      if (!isButtonRawPressed()) {
        state = BUTTON_STATE_DEBOUNCE_RELEASE;
        counter = 0;
        // } else {
        //   if (counter >= 200) {
        //     state = BUTTON_STATE_HELD_3S;
        //     setOutputLedState(LOW);
        //     counter = 0;
        //   } else {
        //     counter++;
        //   }
      }
      break;

      // case BUTTON_STATE_HELD_3S:
      //   if (!isButtonRawPressed()) {
      //     state = BUTTON_STATE_DEBOUNCE_RELEASE;
      //     counter = 0;
      //   } else {
      //     if (counter >= 1000) {
      //       state = BUTTON_STATE_RELEASED;
      //       setOutputLedState(HIGH);
      //       setLedBrightness(0);
      //       state = BUTTON_STATE_DEBOUNCE_RELEASE;
      //       counter = 0;
      //     } else {
      //       counter++;
      //     }
      //   }
      //   break;

    case BUTTON_STATE_DEBOUNCE_RELEASE:
      if (!isButtonRawPressed()) {
        if (counter >= 100) {
          state = BUTTON_STATE_IDLE;
          // state = BUTTON_STATE_RELEASED;
          // setLedBrightness(0);
          // setOutputLedState(HIGH);
          counter = 0;
        } else {
          counter++;
        }
      } else {
        state = BUTTON_STATE_PRESSED;
        counter = 0;
      }

      break;

      // case BUTTON_STATE_RELEASED:
      //   if (!isButtonRawPressed()) {
      //     if (counter >= 100) {
      //       counter = 0;
      //       state = BUTTON_STATE_IDLE;
      //     } else {
      //       counter++;
      //     }
      //   }
      //   break;
  }
  Serial.println(state);
  return state;
}
RouterState routerRestart_processing(RouterState current, ButtonState button_state) {

  static int counter = 0;

  Serial.print("router current=");
  switch (current) {

    case ROUTER_IDLE:
      if (button_state == BUTTON_STATE_PRESSED) {
        current = ROUTER_RESTART;
        setOutputLedState(LOW);
        setLedBrightness(255);
        counter = 0;
      }
      Serial.println("ROUTER_IDLE");
      break;

    case ROUTER_RESTART:
      if (counter >= 1000) {
        current = ROUTER_WAIT;
        setOutputLedState(HIGH);
        setLedBrightness(0);

      } else {
        counter++;
      }
      Serial.println("ROUTER_RESTART");
      break;


    case ROUTER_WAIT:
      if (button_state == BUTTON_STATE_IDLE) {
        current = ROUTER_IDLE;
      }
      Serial.println("ROUTER_WAIT");
      break;
  }
  return current;
}
void loop() {
  Serial.write("1");
  static unsigned long lastTick = 0;
  static RouterState router_state = ROUTER_IDLE;
  static ButtonState button_state = BUTTON_STATE_IDLE;
  if (millis() - lastTick >= 10) {  // 10ms tick
    lastTick = millis();
    button_state = button_processing(button_state);
    router_state = routerRestart_processing(router_state, button_state);
  }
}
