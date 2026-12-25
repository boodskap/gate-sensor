// Solar gate sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a magnetic gate contact. It tells the home
// receiver or a LoRaWAN gateway at once when the gate opens or shuts, and when it was left open.
// Watching the contact is in contact_watch.h, which is the same as in the door sensor. Holding back
// a gate that rattles is in report_pace.h. Sleeping, radio, LoRaWAN and settings are in
// sensor_node.h, which every sensor product shares.
#include "sensor_node.h"

#include "contact_watch.h"
#include "report_pace.h"

ContactWatch gate(D7);  // two contacts in series for a gate with two leaves
ReportPace pace;
bool warned = false;  // the receiver has heard that the gate was left open
bool warning = false, askedEarly = false;  // what is in the report that is on its way

void look() { gate.look(setting(sensorlink::kDoorDelayMin) * 60000UL); }

void prepareSensor() {}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  look();
  askedEarly = gate.news() && readBatteryMv() >= BATTERY_STOP_MV;
  // The warning never waits. A gate that rattles does not stay open for long enough to cause it.
  askedEarly = askedEarly && ((gate.leftOpen() && !warned) || pace.ready());
  return askedEarly;
}

void measure(sensorlink::Report& report, float) {
  look();
  gate.sending();
  warning = gate.leftOpen();
  report.values.add(sensorlink::kOpen, gate.isOpen());
  report.values.add(sensorlink::kLeftOpen, warning);
  report.values.add(sensorlink::kCount, gate.opens());
}

void reported(bool delivered) {
  gate.sent(delivered);
  if (!delivered) return;  // sensor_node.h itself tries less and less often
  warned = warning;
  if (askedEarly) pace.used();
}

void setup() { beginNode(); }
void loop() { runNode(); }
