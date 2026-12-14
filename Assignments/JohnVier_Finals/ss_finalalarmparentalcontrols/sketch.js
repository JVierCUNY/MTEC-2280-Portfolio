let port;

let systemStatus = "WAITING";
let doorStatus = "UNKNOWN";

let message = "Connect to your ESP32-S3";

let askedForStatus = false;


function setup() {

  createCanvas(600, 350);

  // Start serial communication
  port = createSerial();


  // CONNECT BUTTON
  let connectButton = createButton("CONNECT");

  connectButton.position(20, 20);

  connectButton.mousePressed(connectBoard);


  // ARM BUTTON
  let armButton = createButton("ARM");

  armButton.position(150, 20);

  armButton.mousePressed(armAlarm);


  // DISARM BUTTON
  let disarmButton = createButton("DISARM");

  disarmButton.position(230, 20);

  disarmButton.mousePressed(disarmAlarm);

}


function connectBoard() {

  port.open(115200);

  askedForStatus = false;

  message = "Choose your ESP32-S3";

}


function armAlarm() {

  if (port.opened()) {

    if (doorStatus == "OPEN") {

      message = "Close the door first!";

    }

    else {

      port.print("A");

      message = "ARM command sent";

    }

  }

  else {

    message = "Connect first!";

  }

}


function disarmAlarm() {

  if (port.opened()) {

    port.print("D");

    message = "DISARM command sent";

  }

  else {

    message = "Connect first!";

  }

}


function draw() {

  background(25, 30, 42);


  // Ask Arduino for its status after connecting
  if (port.opened() && askedForStatus == false) {

    port.print("S");

    askedForStatus = true;

  }


  // Read messages from Arduino
  while (port.available() > 0) {

    let incoming = port.readUntil("\n");

    if (incoming == "") {

      break;

    }

    let information = incoming.trim().split(",");

    if (information.length == 2) {

      systemStatus = information[0];

      doorStatus = information[1];

    }

  }


  // TITLE
  fill(255);

  textSize(28);

  text("DOOR ALARM", 20, 115);


  // SYSTEM STATUS
  textSize(16);

  fill(180);

  text("SYSTEM STATUS:", 20, 170);


  if (systemStatus == "TRIGGERED") {

    fill(255, 70, 70);

  }

  else if (systemStatus == "ARMED") {

    fill(70, 230, 140);

  }

  else {

    fill(100, 170, 255);

  }

  textSize(26);

  text(systemStatus, 20, 205);


  // DOOR STATUS
  fill(180);

  textSize(16);

  text("DOOR:", 20, 250);


  if (doorStatus == "OPEN") {

    fill(255, 90, 90);

  }

  else {

    fill(70, 230, 140);

  }

  textSize(22);

  text(doorStatus, 100, 250);


  // PIEZO STATUS
  fill(180);

  textSize(16);

  text("PIEZO:", 20, 290);


  fill(255);

  textSize(20);

  if (systemStatus == "TRIGGERED") {

    text("SOUNDING", 100, 290);

  }

  else {

    text("SILENT", 100, 290);

  }


  // CONNECTION MESSAGE
  fill(180);

  textSize(13);

  text(message, 20, 330);

}
