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

//already created:
  registerODEntry(OD_LOCATION_COUNTER_INDEX, OD_LOCATION_COUNTER_SUBINDEX, 0, sizeof(od_location_counter), &od_location_counter); //location 
  registerODEntry(OD_AUTOSTOP_DETECTION_INDEX, OD_AUTOSTOP_DETECTION_SUBINDEX, 0, sizeof(od_autostop_detection), &od_autostop_detection); //autostop

//need to be created: (can all be SDOs) + added to common header file
  registerODEntry(DRIVER_CONTROL_ANNOUNCEMENT_SIGNAL_INDEX, DRIVER_CONTROL_ANNOUNCEMENT_SIGNAL_SUBINDEX, 0, sizeof(driver_control_announcement_signal), &driver_control_announcement_signal); //signal from driver to play the anouncement
  registerODEntry(CUSTOM_MESSAGE_INPUT_SIGNAL_INDEX, CUSTOM_MESSAGE_INPUT_SIGNAL_SUBINDEX, 2, sizeof(custom_message_input_signal), &custom_message_input_signal); //input a custom message to display
  registerODEntry(NOTICE_BOARD_STATE_INDEX, NOTICE_BOARD_STATE_SUBINDEX, 2, sizeof(notice_board_state), &notice_board_state); //is the board currently showing a message


  xTaskCreatePinnedToCore(
    CAN_Task,
    "CAN Task",
    6144,
    &NODE_ID,
    3,
    NULL,
    0
  )


}

void loop() {
  //User Code begin loop() ----------------------------------------------------
  // --- Stopped mode (This is default starting point) ---
  if (nodeOperatingMode == 0x02){ 
    handleCAN(nodeID);
  }

  // --- Pre operational state (This is where you can do checks and make sure that everything is okay) ---
  if (nodeOperatingMode == 0x80){ 
    handleCAN(nodeID);
  }

  // --- Operational state (Normal operating mode) ---
  if (nodeOperatingMode == 0x01){ 
    handleCAN(nodeID);
  }

  //User code end loop() --------------------------------------------------------
}
