#include <CAN_MREx.h>
#include <NOTICE_BOARD.h>
#include "../../../shared/MREx.h"
#include <notice_board_ip.h>

uint8_t NODE_ID = NOTICE_BOARD_ID;

Notice_board notice_board

void setup() {
  
  Serial.begin(115200);

  delay(1000);

  Serial.println("Hello from Notice Board (Node 10)");

  InitCANMREx(TX_GPIO_NUM, RX_GPIO_NUM, NODE_ID);


  pinMode(NOTICE_BOARD_PIN_R, INPUT)
  pinMode(NOTICE_BOARD_PIN_W, OUTPUT)



}

void loop() {
  // put your main code here, to run repeatedly:

}
